#pragma once

#include "decoder/byte_source.h"

#include <algorithm>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <string>

namespace decoder {

class FileByteSource final : public ByteSource {
public:
  explicit FileByteSource(const std::string &path)
      : file_(path, std::ios::binary | std::ios::ate) {
    if (!file_)
      throw std::runtime_error("Cannot open byte source: " + path);

    const std::streamoff end = file_.tellg();
    if (end < 0)
      throw std::runtime_error("Cannot determine file size: " + path);
    size_ = static_cast<Offset>(end);
    position_ = size_;
  }

  Offset size() const override { return size_; }

  std::size_t readAt(Offset offset, std::uint8_t *destination,
                     std::size_t count) override {
    if (count == 0 || offset >= size_)
      return 0;

    const auto bytes = std::min<Offset>(count, size_ - offset);
    if (bytes >
        static_cast<Offset>(std::numeric_limits<std::streamsize>::max())) {
      throw std::length_error("Byte source read is too large");
    }

    if (offset != position_ || !file_) {
      file_.clear();
      file_.seekg(static_cast<std::streamoff>(offset), std::ios::beg);
      if (!file_)
        throw std::runtime_error("Cannot seek in byte source");
      position_ = offset;
    }

    file_.read(reinterpret_cast<char *>(destination),
               static_cast<std::streamsize>(bytes));
    if (file_.bad() || (file_.fail() && !file_.eof())) {
      throw std::runtime_error("Cannot read from byte source");
    }

    const auto bytesRead = static_cast<std::size_t>(file_.gcount());
    position_ += bytesRead;
    return bytesRead;
  }

private:
  std::ifstream file_;
  Offset size_;
  Offset position_;
};

} // namespace decoder
