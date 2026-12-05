#include "instructions/instructions.h"

#include <stdexcept>

namespace instructions {

DispatchResult dispatch(Opcode opcode, Stacks stacks, Variables& variables,
                        Host& host, const Operand& operand) {
    switch (opcode) {
        case Opcode::Const: {
            const auto* value = std::get_if<ConstOperand>(&operand);
            if (!value) throw std::invalid_argument("CONST: expected a constant");
            pushConst(stacks.data, *value);
            return {};
        }
        case Opcode::Pop:
            (void)std::get<std::monostate>(operand);
            pop(stacks.data);
            return {};
        case Opcode::Dup:
            (void)std::get<std::monostate>(operand);
            dup(stacks.data);
            return {};
        case Opcode::Call: {
            const auto* target = std::get_if<CallOperand>(&operand);
            if (!target) throw std::invalid_argument("CALL: expected a call target");
            return {call(stacks.calls, stacks.data, *target)};
        }
        case Opcode::Ret: {
            (void)std::get<std::monostate>(operand);
            const CallFrame frame = ret(stacks.calls, stacks.data);
            if (frame.entryFunction) return {std::nullopt, true};
            return {frame.returnIp};
        }
        case Opcode::Eq:
        case Opcode::Lt:
        case Opcode::Gt:
            (void)std::get<std::monostate>(operand);
            compare(stacks.data, opcode);
            return {};
        case Opcode::Jmp:
            return {std::get<JumpOperand>(operand).targetIp};
        case Opcode::Jmpf:
            return {jumpIfFalse(stacks.data, std::get<JumpOperand>(operand))};
        case Opcode::Get:
            get(stacks.data, variables, std::get<VariableOperand>(operand));
            return {};
        case Opcode::Set:
            set(stacks.data, variables, std::get<VariableOperand>(operand));
            return {};
        case Opcode::Host:
            invokeHost(stacks.data, host, std::get<HostOperand>(operand));
            return {};
        case Opcode::Math:
            calculate(stacks.data, std::get<MathOperand>(operand));
            return {};
    }
    throw std::invalid_argument("Unsupported opcode");
}

} // namespace instructions
