#pragma once

#include "decoder/byte_source.h"
#include "data/types/value_type.h"
#include "instructions/instruction_code.h"

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <variant>

namespace decoder {

struct SectionRange {
    // Absolute byte offsets. The end is exclusive.
    ByteSource::Offset begin;
    ByteSource::Offset end;
};

struct SectionTable {
    SectionRange config;
    SectionRange types;
    SectionRange variables;
    SectionRange strings;
    SectionRange text;
};

SectionTable scanSections(ByteSource& source);

using LineNumber = std::uint32_t;
using StringId = std::uint16_t;
using VariableId = std::uint16_t;

struct Config {
    LineNumber setupLine = 0;
    LineNumber loopLine = 0;
    bool flag2 = true;
    bool useI2c = false;
};

using TypeTable = std::unordered_map<ValueType, ValueType>;
using VariableTypes = std::unordered_map<VariableId, ValueType>;
using StringIndex = std::unordered_map<StringId, ByteSource::Offset>;
using LineIndex = std::unordered_map<LineNumber, ByteSource::Offset>;

using Constant = std::variant<std::monostate, std::int32_t, float, bool, StringId, ValueType>;
// Single numeric operands are interpreted according to operandFormat(code).
using LineOperand = std::variant<std::monostate, Constant,
                                 std::uint16_t, LineNumber>;

struct DecodedLine {
    LineNumber number;
    instructions::InstructionCode code;
    LineOperand operand;
    ByteSource::Offset nextOffset;
};

Config decodeConfig(ByteSource& source, SectionRange range);
TypeTable decodeTypes(ByteSource& source, SectionRange range);
VariableTypes decodeVariables(ByteSource& source, SectionRange range);
StringIndex indexStrings(ByteSource& source, SectionRange range);
std::string decodeString(ByteSource& source, SectionRange range, ByteSource::Offset offset);
LineIndex indexText(ByteSource& source, SectionRange range);
std::optional<DecodedLine> decodeLine(ByteSource& source, SectionRange range,
                                      ByteSource::Offset offset);

} // namespace decoder
