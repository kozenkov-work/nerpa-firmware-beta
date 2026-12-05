#include "instructions/instructions.h"

#include <stdexcept>

namespace instructions {

std::uint64_t call(CallStack& calls, const DataStack& data, CallOperand operand) {
    calls.push({operand.returnIp, data.size(), false});
    return operand.targetIp;
}

CallFrame ret(CallStack& calls, const DataStack& data) {
    const CallFrame frame = calls.pop();
    if (data.size() != frame.stackBase + 1) {
        calls.push(frame);
        throw std::runtime_error("RET: function must return exactly one value");
    }
    return frame;
}

std::optional<std::uint64_t> jumpIfFalse(DataStack& data, JumpOperand operand) {
    if (data.pop().get<Bool>()) return std::nullopt;
    return operand.targetIp;
}

} // namespace instructions
