#pragma once

#include <cstdint>

enum class OpCode : std::uint8_t {
    CONST,
    POP,
    DUP,
    MATH,
    GET,
    SET,
    ADD,
    SUB,
    MUL,
    DIV,
    MOD,
    EQ,
    LT,
    GT,
    HALT,
    JMP,
    JMPF,
    CALL,
    RET,
    HOST
};
