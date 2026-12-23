#include "decoder/parsing.h"

namespace decoder {

TypeTable decodeTypes(ByteSource& source, SectionRange range) {
    parsing::Reader reader(source, range, range.begin);
    TypeTable types;
    std::string line;
    while (reader.next(line)) {
        if (parsing::trim(line).empty()) continue;
        auto [key, body] = parsing::splitRecord(line);
        const auto id = parsing::valueType(key);
        if (id <= ValueType::Array ||
            parsing::valueType(parsing::takeToken(body)) != ValueType::Array) {
            throw std::runtime_error("Invalid array type declaration");
        }
        const auto element = parsing::valueType(body);
        if (element == ValueType::Array || !types.emplace(id, element).second) {
            throw std::runtime_error("Missing element type ID or duplicate array type");
        }
    }

    // Follow forward references iteratively. Cycles could leak reference-counted arrays.
    enum class State { Visiting, Done };
    std::unordered_map<ValueType, State> states;
    for (const auto& entry : types) {
        auto id = entry.first;
        while (id > ValueType::Array) {
            const auto [it, inserted] = states.emplace(id, State::Visiting);
            if (!inserted) {
                if (it->second == State::Visiting) throw std::runtime_error("Cyclic array type");
                break;
            }
            const auto type = types.find(id);
            if (type == types.end()) throw std::runtime_error("Unknown array element type");
            id = type->second;
        }
        for (id = entry.first; id > ValueType::Array && states.at(id) == State::Visiting;
             id = types.at(id)) {
            states.at(id) = State::Done;
        }
    }
    return types;
}

VariableTypes decodeVariables(ByteSource& source, SectionRange range) {
    parsing::Reader reader(source, range, range.begin);
    VariableTypes variables;
    std::string line;

    while (reader.next(line)) {
        if (parsing::trim(line).empty()) continue;
        const auto [key, tag] = parsing::splitRecord(line);
        const auto id = parsing::variableId(key);
        if (!variables.emplace(id, parsing::valueType(tag)).second) {
            throw std::runtime_error("Duplicate variable ID");
        }
    }
    return variables;
}

} // namespace decoder
