#include "instructions/handlers/math/math.h"

#include <cmath>
#include <string>
#include <string_view>

namespace instructions::math {
namespace {

template <class T>
T parseNumber(Str text) {
    if (text.len == 0) throw std::runtime_error("MATH: empty numeric string");
    const auto* end = text.data + text.len;
    T value{};
    const auto [next, error] = std::from_chars(text.data, end, value);
    if (error != std::errc{} || next != end) {
        throw std::runtime_error("MATH: invalid numeric string");
    }
    return value;
}

} // namespace

Value runStr(DataStack& stack, Operation operation) {
    switch (operation) {
        case Operation::Add:
            return binary<Str>(stack, [](Str a, Str b) {
                std::string text;
                if (a.len) text.append(a.data, a.len);
                if (b.len) text.append(b.data, b.len);
                return Value::fromString({text.data(), text.size()});
            });
        case Operation::ToInt:
            return unary<Str>(stack, parseNumber<Int>);
        case Operation::ToFloat:
            return unary<Str>(stack, [](Str text) {
                const auto value = parseNumber<Float>(text);
                if (!std::isfinite(value)) throw std::runtime_error("MATH: float must be finite");
                return value;
            });
        case Operation::ToBool:
            return unary<Str>(stack, [](Str text) {
                const auto word = text.len ? std::string_view{text.data, text.len} : std::string_view{};
                if (word == "true") return true;
                if (word == "false") return false;
                throw std::runtime_error("MATH: expected true or false");
            });
        default:
            throw std::runtime_error("MATH: unsupported str operation");
    }
}

} // namespace instructions::math
