#include "decoder/parsing.h"

#include <algorithm>
#include <cstring>
#include <limits>

namespace decoder::parsing {

Reader::Reader(ByteSource& source, SectionRange range, ByteSource::Offset offset)
    : source_(source), position_(offset), end_(range.end) {
    if (offset < range.begin || offset > range.end || range.end > source.size()) {
        throw std::out_of_range("Reader offset or section range is invalid");
    }
}

bool Reader::next(std::string& line) {
    line.clear();
    if (position_ == end_) return false;

    while (position_ < end_) {
        if (cursor_ == count_) {
            count_ = static_cast<std::size_t>(
                std::min<ByteSource::Offset>(bytes_.size(), end_ - position_));
            if (source_.readAt(position_, bytes_.data(), count_) != count_) {
                throw std::runtime_error("Unexpected EOF while reading a section");
            }
            cursor_ = 0;
        }

        const auto* first = bytes_.data() + cursor_;
        const auto* end = bytes_.data() + count_;
        const auto* newline = std::find(first, end, '\n');
        const auto length = static_cast<std::size_t>(newline - first);
        line.append(reinterpret_cast<const char*>(first), length);
        const auto consumed = length + (newline != end);
        cursor_ += consumed;
        position_ += consumed;
        if (newline != end) break;
    }

    if (!line.empty() && line.back() == '\r') line.pop_back();
    return true;
}

std::string_view trim(std::string_view text) {
    const auto first = text.find_first_not_of(" \t");
    if (first == std::string_view::npos) return {};
    return text.substr(first, text.find_last_not_of(" \t") - first + 1);
}

std::pair<std::string_view, std::string_view> splitRecord(std::string_view line) {
    const auto colon = line.find(':');
    if (colon == std::string_view::npos) throw std::runtime_error("Expected ':' in section record");
    return {trim(line.substr(0, colon)), trim(line.substr(colon + 1))};
}

std::string_view takeToken(std::string_view& text) {
    text = trim(text);
    const auto end = text.find_first_of(" \t");
    const auto token = text.substr(0, end);
    text = end == std::string_view::npos ? std::string_view{} : trim(text.substr(end));
    return token;
}

ValueType valueType(std::string_view text) {
    const auto tag = hex<std::uint8_t>(text, 2);
    switch (static_cast<ValueType>(tag)) {
        case ValueType::Int:
        case ValueType::Float:
        case ValueType::Bool:
        case ValueType::Str:
        case ValueType::None:
            return static_cast<ValueType>(tag);
        case ValueType::Array:
            break;
    }
    throw std::runtime_error("Unknown type in text program: " + std::string(text));
}

bool boolean(std::string_view text) {
    if (text == "0") return false;
    if (text == "1") return true;
    throw std::runtime_error("Expected 0 or 1 for bool");
}

VariableId variableId(std::string_view text) {
    return text.substr(0, 2) == "0x" ? hex<VariableId>(text) : integer<VariableId>(text);
}

std::int32_t signedWord(std::string_view text) {
    const auto bits = hex<std::uint32_t>(text, 8);
    if (bits <= std::numeric_limits<std::int32_t>::max()) {
        return static_cast<std::int32_t>(bits);
    }
    return static_cast<std::int32_t>(static_cast<std::int64_t>(bits) - 0x100000000LL);
}

float floating(std::string_view text) {
    const auto bits = hex<std::uint32_t>(text, 8);
    static_assert(sizeof(float) == sizeof(bits) && std::numeric_limits<float>::is_iec559,
                  "CONST float requires IEEE 754 binary32");
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

} // namespace decoder::parsing
