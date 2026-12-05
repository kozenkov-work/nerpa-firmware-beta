#pragma once

#include "data/value.h"
#include "stacks/fixed_stack.hpp"

using DataStack = FixedStack<Value, 128>;
