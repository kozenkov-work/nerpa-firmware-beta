#include "decoder/parsing.h"

namespace decoder {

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
