#include "decoder/parsing.h"

namespace decoder {
namespace {

std::pair<StringId, std::string_view> stringRecord(std::string_view line) {
    const auto [key, value] = parsing::splitRecord(line);
    if (value.size() < 2 || value.front() != '"' || value.back() != '"') {
        throw std::runtime_error("String must be enclosed in double quotes");
    }
    return {parsing::hex<StringId>(key), value.substr(1, value.size() - 2)};
}

} // namespace

StringIndex indexStrings(ByteSource& source, SectionRange range) {
    parsing::Reader reader(source, range, range.begin);
    StringIndex strings;
    std::string line;

    while (reader.position() < range.end) {
        const auto offset = reader.position();
        reader.next(line);
        if (parsing::trim(line).empty()) continue;
        const auto id = stringRecord(line).first;
        if (!strings.emplace(id, offset).second) {
            throw std::runtime_error("Duplicate string ID");
        }
    }
    return strings;
}

std::string decodeString(ByteSource& source, SectionRange range, ByteSource::Offset offset) {
    parsing::Reader reader(source, range, offset);
    std::string line;
    if (!reader.next(line)) throw std::runtime_error("No string at requested offset");
    return std::string(stringRecord(line).second);
}

} // namespace decoder
