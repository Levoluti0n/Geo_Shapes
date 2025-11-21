#include "core/CommandContext.h"

#include "common/LogSink.h"
#include "io/ICommandFileReader.h"

namespace gshapes::core
{

CommandContext::CommandContext(CanvasState& canvas, common::ILogSink& log, io::ICommandFileReader& reader)
    : canvas_(canvas)
    , logSink_(log)
    , fileReader_(reader)
{
}

}

