#include "decoder/parsing.h"

#include "instructions/operand_format.h"

namespace decoder {
namespace {

using instructions::InstructionCode;

InstructionCode instructionCodeFromName(std::string_view name) {
    constexpr std::pair<std::string_view, InstructionCode> names[] = {
        {"CONST", InstructionCode::Const}, {"POP", InstructionCode::Pop}, {"DUP", InstructionCode::Dup},
        {"OP", InstructionCode::Op}, {"EQ", InstructionCode::Eq}, {"LT", InstructionCode::Lt},
        {"GT", InstructionCode::Gt}, {"JMP", InstructionCode::Jmp}, {"JMPF", InstructionCode::Jmpf},
        {"CALL", InstructionCode::Call}, {"RET", InstructionCode::Ret}, {"GET", InstructionCode::Get},
        {"SET", InstructionCode::Set}, {"HOST", InstructionCode::Host},
    };
    for (const auto& [label, code] : names) {
        if (name == label) return code;
    }
    throw std::runtime_error("Unknown instruction: " + std::string(name));
}

Constant constant(ValueType type, std::string_view value) {
    switch (type) {
        case ValueType::Int: return parsing::signedWord(value);
        case ValueType::Float: return parsing::floating(value);
        case ValueType::Bool: return parsing::boolean(value);
        case ValueType::Str: return parsing::hex<StringId>(value);
        case ValueType::None:
            if (value == "0") return std::monostate{};
            throw std::runtime_error("CONST: none value must be 0");
        case ValueType::Array: {
            const auto id = parsing::valueType(value);
            if (id <= ValueType::Array) throw std::runtime_error("CONST: expected array type ID");
            return id;
        }
    }
    throw std::runtime_error("CONST: unsupported type");
}

LineOperand decodeOperand(InstructionCode code, std::string_view text) {
    using instructions::OperandKind;
    const auto kind = instructions::operandFormat(code).kind;
    const auto first = parsing::takeToken(text);
    const auto second = kind == OperandKind::Constant ? parsing::takeToken(text) : std::string_view{};
    if (!text.empty() || (kind == OperandKind::None && !first.empty())) {
        throw std::runtime_error("Unexpected instruction operand");
    }

    switch (kind) {
        case OperandKind::None: return std::monostate{};
        case OperandKind::Constant: return constant(parsing::valueType(first), second);
        case OperandKind::OperationId: return parsing::hex<std::uint16_t>(first, 4);
        case OperandKind::VariableId: return parsing::variableId(first);
        case OperandKind::Address: return parsing::integer<LineNumber>(first);
        case OperandKind::HostId: return parsing::hex<std::uint16_t>(first, first.size() == 4 ? 2 : 4);
    }
    throw std::runtime_error("Unknown operand kind");
}

} // namespace

LineIndex indexText(ByteSource& source, SectionRange range) {
    parsing::Reader reader(source, range, range.begin);
    LineIndex index;
    std::string line;

    while (reader.position() < range.end) {
        const auto offset = reader.position();
        reader.next(line);
        if (parsing::trim(line).empty()) continue;
        const auto number = parsing::integer<LineNumber>(parsing::splitRecord(line).first);
        if (!index.emplace(number, offset).second) {
            throw std::runtime_error("Duplicate code line");
        }
    }
    return index;
}

std::optional<DecodedLine> decodeLine(ByteSource& source, SectionRange range,
                                      ByteSource::Offset offset) {
    parsing::Reader reader(source, range, offset);
    std::string line;
    while (reader.next(line)) {
        if (parsing::trim(line).empty()) continue;
        auto [key, body] = parsing::splitRecord(line);
        const auto number = parsing::integer<LineNumber>(key);
        const auto code = instructionCodeFromName(parsing::takeToken(body));
        return DecodedLine{number, code, decodeOperand(code, body), reader.position()};
    }
    return std::nullopt;
}

} // namespace decoder
