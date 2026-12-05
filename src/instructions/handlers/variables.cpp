#include "instructions/instructions.h"

#include <stdexcept>
#include <utility>

namespace instructions {

void get(DataStack& data, const Variables& variables, VariableOperand operand) {
    data.push(variables.at(operand.id));
}

void set(DataStack& data, Variables& variables, VariableOperand operand) {
    auto& variable = variables.at(operand.id);
    auto value = data.pop();
    if (value.type() != variable.type()) {
        throw std::runtime_error("SET: variable type mismatch");
    }
    variable = std::move(value);
}

} // namespace instructions
