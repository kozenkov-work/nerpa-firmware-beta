#pragma once

#include "instructions/instruction_code.h"
#include "stacks/call_stack.h"
#include "stacks/data_stack.h"

#include <cstdint>
#include <optional>
#include <unordered_map>
#include <variant>

class Host;

namespace instructions {

// Decoded CONST operands. The caller resolves a string ID to its bytes.
using ConstOperand = std::variant<std::monostate, Int, Float, Bool, Str, ArrayType>;

struct Stacks {
    DataStack& data;
    CallStack& calls;
};

struct CallOperand {
    std::uint64_t targetIp;
    std::uint64_t returnIp;
};

struct JumpOperand { std::uint64_t targetIp; };
struct VariableOperand { std::uint16_t id; };
struct HostOperand { std::uint16_t id; };
struct OperationOperand { std::uint16_t id; };

using Operand = std::variant<std::monostate, ConstOperand, CallOperand,
                             JumpOperand, VariableOperand, HostOperand, OperationOperand>;
using Variables = std::unordered_map<std::uint16_t, Value>;

struct DispatchResult {
    std::optional<std::uint64_t> nextIp;
    bool returnedFromEntry = false;
};

DispatchResult dispatch(InstructionCode code, Stacks stacks, Variables& variables,
                        Host& host, const Operand& operand = {});

void pushConst(DataStack& stack, const ConstOperand& operand);
void pop(DataStack& stack);
void dup(DataStack& stack);

std::uint64_t call(CallStack& calls, const DataStack& data, CallOperand operand);
CallFrame ret(CallStack& calls, const DataStack& data);
std::optional<std::uint64_t> jumpIfFalse(DataStack& data, JumpOperand operand);
void compare(DataStack& data, InstructionCode code);
void get(DataStack& data, const Variables& variables, VariableOperand operand);
void set(DataStack& data, Variables& variables, VariableOperand operand);
void invokeHost(DataStack& data, Host& host, HostOperand operand);
void executeOperation(DataStack& data, OperationOperand operand);

} // namespace instructions
