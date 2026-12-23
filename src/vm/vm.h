#pragma once

#include "decoder/decoder.h"
#include "hosts/shared/host.h"
#include "instructions/instructions.h"

namespace nerpa {

enum class StepResult : std::uint8_t {
    Continue,
    Stopped,
};

class VM {
public:
    // The source must stay alive and unchanged while the program is running.
    void prepare(decoder::ByteSource& source);
    StepResult step(Host& host);

private:
    using Offset = decoder::ByteSource::Offset;

    void executeNext(Host& host);

    decoder::ByteSource* source_ = nullptr;
    decoder::SectionTable sections_{};
    decoder::TypeTable types_;
    decoder::StringIndex strings_;
    decoder::LineIndex lines_;
    instructions::Variables variables_;
    DataStack data_;
    CallStack calls_;
    Offset ip_ = 0;
    Offset loopIp_ = 0;
    bool started_ = false;
    bool running_ = false;
};

} // namespace nerpa
