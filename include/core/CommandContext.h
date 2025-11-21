#pragma once

#include "core/CanvasState.h"

namespace gshapes::common
{
class ILogSink;
}

namespace gshapes::io
{
class ICommandFileReader;
}

namespace gshapes::core
{

class CommandContext
{
public:
    CommandContext(CanvasState& canvas, common::ILogSink& log, io::ICommandFileReader& reader);

    CanvasState& canvas() noexcept { return canvas_; }
    common::ILogSink& log() noexcept { return logSink_; }
    io::ICommandFileReader& fileReader() noexcept { return fileReader_; }

private:
    CanvasState& canvas_;
    common::ILogSink& logSink_;
    io::ICommandFileReader& fileReader_;
};

}

