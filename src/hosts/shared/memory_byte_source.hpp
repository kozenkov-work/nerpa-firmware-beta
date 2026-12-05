#pragma once

#include "decoder/byte_source.h"

#include <algorithm>
#include <cstring>
#include <string>
#include <utility>

namespace decoder {

class MemoryByteSource final : public ByteSource {
public:
    explicit MemoryByteSource(std::string bytes) : bytes_(std::move(bytes)) {}

    Offset size() const override { return bytes_.size(); }

    std::size_t readAt(Offset offset, std::uint8_t* destination,
                       std::size_t count) override {
        if (count == 0 || offset >= size()) return 0;
        const auto start = static_cast<std::size_t>(offset);
        const auto length = std::min(count, bytes_.size() - start);
        std::memcpy(destination, bytes_.data() + start, length);
        return length;
    }

private:
    std::string bytes_;
};

} // namespace decoder
