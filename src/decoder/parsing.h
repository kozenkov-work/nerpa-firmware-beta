#pragma once

#include "decoder/decoder.h"

#include <array>
#include <charconv>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace decoder::parsing {

class Reader {
public:
    Reader(ByteSource& source, SectionRange range, ByteSource::Offset offset);

    ByteSource::Offset position() const { return position_; }
    bool next(std::string& line);

private:
    ByteSource& source_;
    ByteSource::Offset position_;
    ByteSource::Offset end_;
    std::array<std::uint8_t, 256> bytes_;
    std::size_t cursor_ = 0;
    std::size_t count_ = 0;
};

std::string_view trim(std::string_view text);
std::pair<std::string_view, std::string_view> splitRecord(std::string_view line);
std::string_view takeToken(std::string_view& text);
ValueType valueType(std::string_view text);
VariableId variableId(std::string_view text);
bool boolean(std::string_view text);
std::int32_t signedWord(std::string_view text);
float floating(std::string_view text);

template <class T>
T integer(std::string_view text, int base = 10) {
    T value{};
    if (text.empty()) throw std::runtime_error("Missing integer");
    const auto* end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, value, base);
    if (parsed.ec != std::errc{} || parsed.ptr != end) {
        throw std::runtime_error("Invalid integer: " + std::string(text));
    }
    return value;
}

template <class T>
T hex(std::string_view text, std::size_t digits = 0) {
    if (text.substr(0, 2) != "0x" ||
        (digits != 0 && text.size() != digits + 2)) {
        throw std::runtime_error("Invalid hexadecimal operand: " + std::string(text));
    }
    return integer<T>(text.substr(2), 16);
}

} // namespace decoder::parsing
