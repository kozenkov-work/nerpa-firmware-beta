#include "instructions/operand_format.h"

#include <stdexcept>

namespace instructions {

OperandFormat operandFormat(InstructionCode code) {
    switch (code) {
        case InstructionCode::Const:
            return {OperandKind::Constant, std::nullopt};
        case InstructionCode::Op:
            return {OperandKind::OperationId, 2};
        case InstructionCode::Get:
        case InstructionCode::Set:
            return {OperandKind::VariableId, std::nullopt};
        case InstructionCode::Jmp:
        case InstructionCode::Jmpf:
        case InstructionCode::Call:
            return {OperandKind::Address, std::nullopt};
        case InstructionCode::Host:
            return {OperandKind::HostId, 2};
        case InstructionCode::Pop:
        case InstructionCode::Dup:
        case InstructionCode::Eq:
        case InstructionCode::Lt:
        case InstructionCode::Gt:
        case InstructionCode::Ret:
            return {OperandKind::None, 0};
    }

    throw std::invalid_argument("Unknown instruction code");
}

} // namespace instructions
