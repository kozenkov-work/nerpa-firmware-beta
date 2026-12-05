#include "decoder/parsing.h"

namespace decoder {

Config decodeConfig(ByteSource& source, SectionRange range) {
    parsing::Reader reader(source, range, range.begin);
    Config config;
    std::array<bool, 4> seen{};
    std::string line;

    while (reader.next(line)) {
        if (parsing::trim(line).empty()) continue;
        const auto [key, value] = parsing::splitRecord(line);
        const auto id = parsing::integer<unsigned>(key);
        if (id >= seen.size()) throw std::runtime_error("Unknown config ID");
        if (seen[id]) throw std::runtime_error("Duplicate config ID");
        seen[id] = true;

        switch (id) {
            case 0: config.setupLine = parsing::integer<LineNumber>(value); break;
            case 1: config.loopLine = parsing::integer<LineNumber>(value); break;
            case 2: config.flag2 = parsing::boolean(value); break;
            case 3: config.useI2c = parsing::boolean(value); break;
        }
    }

    if (!seen[1]) throw std::runtime_error("Missing required config ID 1 (loop line)");
    return config;
}

} // namespace decoder
