#include "vm/vm.h"

#include <stdexcept>
#include <type_traits>
#include <utility>

namespace nerpa {
namespace {

decoder::ByteSource::Offset lineOffset(const decoder::LineIndex& lines,
                                      decoder::LineNumber number) {
    const auto line = lines.find(number);
    if (line == lines.end()) {
        throw std::runtime_error("Unknown program line: " + std::to_string(number));
    }
    return line->second;
}

ArrayType arrayType(const decoder::TypeTable& types, ValueType id) {
    const auto it = types.find(id);
    if (it == types.end()) throw std::runtime_error("Unknown array type ID");
    return {id, it->second};
}

Value defaultValue(ValueType type, const decoder::TypeTable& types) {
    if (type > ValueType::Array) return Value::emptyArray(arrayType(types, type));
    switch (type) {
        case ValueType::Int: return Value{Int{0}};
        case ValueType::Float: return Value{Float{0}};
        case ValueType::Bool: return Value{Bool{false}};
        case ValueType::Str: return Value::fromString({});
        case ValueType::None: return Value{};
        case ValueType::Array: break;
    }
    throw std::runtime_error("Unsupported variable type");
}

} // namespace

void VM::prepare(decoder::ByteSource& source) {
    const auto sections = decoder::scanSections(source);
    const auto config = decoder::decodeConfig(source, sections.config);
    instructions::Variables variables;
    auto definitions = decoder::decodeTypes(source, sections.types);
    const auto types = decoder::decodeVariables(source, sections.variables);
    variables.reserve(types.size());
    for (const auto& [id, type] : types) {
        variables.emplace(id, defaultValue(type, definitions));
    }
    auto strings = decoder::indexStrings(source, sections.strings);
    auto lines = decoder::indexText(source, sections.text);
    const auto setupIp = lineOffset(lines, config.setupLine);
    const auto loopIp = lineOffset(lines, config.loopLine);

    source_ = &source;
    sections_ = sections;
    types_ = std::move(definitions);
    strings_ = std::move(strings);
    lines_ = std::move(lines);
    variables_ = std::move(variables);
    data_.clear();
    calls_.clear();
    calls_.push({0, 0, true});
    ip_ = setupIp;
    loopIp_ = loopIp;
    started_ = false;
    running_ = true;
}

StepResult VM::step(Host& host) {
    if (!running_) return StepResult::Stopped;

    try {
        if (!started_) {
            host.startProgram();
            started_ = true;
        }
        if (host.shouldStop()) {
            running_ = false;
            return StepResult::Stopped;
        }

        executeNext(host);
        return StepResult::Continue;
    } catch (...) {
        running_ = false;
        throw;
    }
}

void VM::executeNext(Host& host) {
    const auto line = decoder::decodeLine(*source_, sections_.text, ip_);
    if (!line) throw std::runtime_error("Function reached end of text without RET");

    using instructions::InstructionCode;
    instructions::Operand operand;
    std::string text;
    switch (line->code) {
        case InstructionCode::Const:
            operand = std::visit([&](auto value) -> instructions::ConstOperand {
                if constexpr (std::is_same_v<decltype(value), decoder::StringId>) {
                    const auto entry = strings_.find(value);
                    if (entry == strings_.end()) {
                        throw std::runtime_error("CONST: unknown string ID " + std::to_string(value));
                    }
                    text = decoder::decodeString(*source_, sections_.strings, entry->second);
                    return Str{text.data(), text.size()};
                } else if constexpr (std::is_same_v<decltype(value), ValueType>) {
                    return arrayType(types_, value);
                } else {
                    return value;
                }
            }, std::get<decoder::Constant>(line->operand));
            break;
        case InstructionCode::Call:
            operand = instructions::CallOperand{
                lineOffset(lines_, std::get<decoder::LineNumber>(line->operand)),
                line->nextOffset,
            };
            break;
        case InstructionCode::Jmp:
        case InstructionCode::Jmpf:
            operand = instructions::JumpOperand{
                lineOffset(lines_, std::get<decoder::LineNumber>(line->operand)),
            };
            break;
        case InstructionCode::Get:
        case InstructionCode::Set:
            operand = instructions::VariableOperand{std::get<decoder::VariableId>(line->operand)};
            break;
        case InstructionCode::Host:
            operand = instructions::HostOperand{std::get<std::uint16_t>(line->operand)};
            break;
        case InstructionCode::Op:
            operand = instructions::OperationOperand{std::get<std::uint16_t>(line->operand)};
            break;
        default:
            break;
    }

    const auto result = instructions::dispatch(line->code, {data_, calls_}, variables_, host, operand);
    if (result.returnedFromEntry) {
        data_.pop();
        calls_.push({0, data_.size(), true});
        ip_ = loopIp_;
    } else {
        ip_ = result.nextIp.value_or(line->nextOffset);
    }
}

} // namespace nerpa
