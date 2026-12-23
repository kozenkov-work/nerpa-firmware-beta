#pragma once

#include "instructions/instruction_code.h"

#include <cstddef>
#include <cstdint>
#include <optional>

namespace instructions {

enum class OperandKind : std::uint8_t {
    None,
    Constant,
    OperationId,
    VariableId,
    Address,
    HostId,
};

struct OperandFormat {
    OperandKind kind;
    // Total operand width when fixed by the binary format, excluding the instruction code.
    std::optional<std::size_t> fixedBytes;
};

OperandFormat operandFormat(InstructionCode code);

} // namespace instructions
