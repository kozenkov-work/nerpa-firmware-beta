#pragma once

#include <cstdint>

namespace instructions {

enum class InstructionCode : std::uint8_t {
    Const = 0x00,
    Pop = 0x01,
    Dup = 0x02,
    Op = 0x03,
    Get = 0x04,
    Set = 0x05,
    Eq = 0x0B,
    Lt = 0x0C,
    Gt = 0x0D,
    Jmp = 0x0F,
    Jmpf = 0x10,
    Call = 0x11,
    Ret = 0x12,
    Host = 0x13,
};

} // namespace instructions
