#pragma once

#include "core/Command.h"
#include "core/CommandContext.h"

#include <string_view>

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

class CanvasState;
class CommandContext;

class CommandExecutor
{
public:
    CommandExecutor(CanvasState& canvas, common::ILogSink& log, io::ICommandFileReader& fileReader);
    CommandResult execute(std::string_view commandText);

private:
    CommandContext context_;
};

}
