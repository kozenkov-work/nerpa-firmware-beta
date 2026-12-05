#pragma once

#include "instructions/opcode.h"

#include <cstddef>
#include <cstdint>
#include <optional>

namespace instructions {

enum class OperandKind : std::uint8_t {
    None,
    Constant,
    MathId,
    VariableId,
    Address,
    HostId,
};

struct OperandFormat {
    OperandKind kind;
    // Total operand width when fixed by the binary format, excluding the opcode.
    std::optional<std::size_t> fixedBytes;
};

OperandFormat operandFormat(Opcode opcode);

} // namespace instructions
