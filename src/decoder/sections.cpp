#include "decoder/decoder.h"

#include <algorithm>
#include <array>
#include <stdexcept>
#include <string>
#include <string_view>

namespace decoder {
namespace {

struct SectionLabel {
    std::string_view label;
    SectionRange SectionTable::* range;
};

constexpr std::array<SectionLabel, 5> labels{{
    {"*config", &SectionTable::config},
    {"*types", &SectionTable::types},
    {"*variables", &SectionTable::variables},
    {"*strings", &SectionTable::strings},
    {"*text", &SectionTable::text},
}};

} // namespace

SectionTable scanSections(ByteSource& source) {
    SectionTable sections{};
    SectionRange* current = nullptr;
    std::size_t nextSection = 0;
    const auto end = source.size();

    std::array<std::uint8_t, 256> bytes;
    // Keep only enough of each line to recognize a label, CR, and extra text.
    std::array<char, sizeof("*variables\r")> prefix;
    std::size_t prefixSize = 0;
    ByteSource::Offset lineBegin = 0;

    const auto finishLine = [&](ByteSource::Offset nextLine) {
        std::string_view line(prefix.data(), prefixSize);
        prefixSize = 0;
        if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
        if (line.empty()) return;

        if (line.front() != '*') {
            if (!current) throw std::runtime_error("Data outside a section");
            return;
        }

        for (std::size_t i = 0; i < labels.size(); ++i) {
            if (line != labels[i].label) continue;
            if (i < nextSection) {
                throw std::runtime_error("Sections are repeated or out of contract order");
            }
            if (i > nextSection) {
                throw std::runtime_error("Missing section: " + std::string(labels[nextSection].label));
            }
            if (current) current->end = lineBegin;
            current = &(sections.*labels[i].range);
            *current = {nextLine, end};
            nextSection = i + 1;
            return;
        }
        throw std::runtime_error("Unknown section label at byte " + std::to_string(lineBegin));
    };

    for (ByteSource::Offset offset = 0; offset < end;) {
        const auto count = static_cast<std::size_t>(
            std::min<ByteSource::Offset>(bytes.size(), end - offset));
        if (source.readAt(offset, bytes.data(), count) != count) {
            throw std::runtime_error("Unexpected EOF while scanning sections");
        }
        for (std::size_t i = 0; i < count; ++i) {
            if (bytes[i] == '\n') {
                const auto nextLine = offset + i + 1;
                finishLine(nextLine);
                lineBegin = nextLine;
            } else if (prefixSize < prefix.size()) {
                prefix[prefixSize++] = static_cast<char>(bytes[i]);
            }
        }
        offset += count;
    }

    if (lineBegin != end) finishLine(end);
    if (nextSection != labels.size()) {
        throw std::runtime_error("Missing section: " + std::string(labels[nextSection].label));
    }
    return sections;
}

} // namespace decoder
