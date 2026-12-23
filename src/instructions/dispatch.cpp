#include "instructions/instructions.h"

#include <stdexcept>

namespace instructions {

DispatchResult dispatch(InstructionCode code, Stacks stacks, Variables& variables,
                        Host& host, const Operand& operand) {
    switch (code) {
        case InstructionCode::Const: {
            const auto* value = std::get_if<ConstOperand>(&operand);
            if (!value) throw std::invalid_argument("CONST: expected a constant");
            pushConst(stacks.data, *value);
            return {};
        }
        case InstructionCode::Pop:
            (void)std::get<std::monostate>(operand);
            pop(stacks.data);
            return {};
        case InstructionCode::Dup:
            (void)std::get<std::monostate>(operand);
            dup(stacks.data);
            return {};
        case InstructionCode::Call: {
            const auto* target = std::get_if<CallOperand>(&operand);
            if (!target) throw std::invalid_argument("CALL: expected a call target");
            return {call(stacks.calls, stacks.data, *target)};
        }
        case InstructionCode::Ret: {
            (void)std::get<std::monostate>(operand);
            const CallFrame frame = ret(stacks.calls, stacks.data);
            if (frame.entryFunction) return {std::nullopt, true};
            return {frame.returnIp};
        }
        case InstructionCode::Eq:
        case InstructionCode::Lt:
        case InstructionCode::Gt:
            (void)std::get<std::monostate>(operand);
            compare(stacks.data, code);
            return {};
        case InstructionCode::Jmp:
            return {std::get<JumpOperand>(operand).targetIp};
        case InstructionCode::Jmpf:
            return {jumpIfFalse(stacks.data, std::get<JumpOperand>(operand))};
        case InstructionCode::Get:
            get(stacks.data, variables, std::get<VariableOperand>(operand));
            return {};
        case InstructionCode::Set:
            set(stacks.data, variables, std::get<VariableOperand>(operand));
            return {};
        case InstructionCode::Host:
            invokeHost(stacks.data, host, std::get<HostOperand>(operand));
            return {};
        case InstructionCode::Op:
            executeOperation(stacks.data, std::get<OperationOperand>(operand));
            return {};
    }
    throw std::invalid_argument("Unsupported instruction code");
}

} // namespace instructions
