#pragma once

#include <cstddef>
#include <cstdint>

namespace decoder {

class ByteSource {
public:
  using Offset = std::uint64_t;

  virtual ~ByteSource() = default;

  virtual Offset size() const = 0;

  // Read from an absolute byte offset into caller-provided storage.
  // A short read means EOF. I/O failures are reported by exception.
  // destination must have room for count bytes, or may be null if count is
  // zero.
  virtual std::size_t readAt(Offset offset, std::uint8_t *destination,
                             std::size_t count) = 0;
};

} // namespace decoder
