#pragma once

#include <cstdint>

enum class ValueType : std::uint16_t {
  Int = 0x00,
  Float = 0x01,
  Bool = 0x02,
  Str = 0x03,
  None = 0x04,
  Array = 0x05,
};

struct ArrayType {
    ValueType id;
    ValueType element;
};
