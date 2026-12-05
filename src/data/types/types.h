#pragma once

#include "data/types/buffer_view.hpp"
#include "data/types/value_type.h"

#include <cstdint>

class Value;

using Int = std::int32_t;
using Float = float;
using Bool = bool;

// These ranges borrow storage from a Value.
using Str = BufferView<char>;
using Array = BufferView<Value>;
