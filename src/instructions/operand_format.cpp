#include "instructions/operand_format.h"

#include <stdexcept>

namespace instructions {

OperandFormat operandFormat(Opcode opcode) {
    switch (opcode) {
        case Opcode::Const:
            return {OperandKind::Constant, std::nullopt};
        case Opcode::Math:
            return {OperandKind::MathId, 2};
        case Opcode::Get:
        case Opcode::Set:
            return {OperandKind::VariableId, std::nullopt};
        case Opcode::Jmp:
        case Opcode::Jmpf:
        case Opcode::Call:
            return {OperandKind::Address, std::nullopt};
        case Opcode::Host:
            return {OperandKind::HostId, 1};
        case Opcode::Pop:
        case Opcode::Dup:
        case Opcode::Eq:
        case Opcode::Lt:
        case Opcode::Gt:
        case Opcode::Ret:
            return {OperandKind::None, 0};
    }

    throw std::invalid_argument("Unknown opcode");
}

} // namespace instructions
