#include "core/CommandExecutor.h"

#include "core/CommandContext.h"
#include "core/CommandParser.h"

namespace gshapes::core
{

CommandExecutor::CommandExecutor(CanvasState& canvas, common::ILogSink& log, io::ICommandFileReader& fileReader)
    : context_(canvas, log, fileReader)
{
}

CommandResult CommandExecutor::execute(std::string_view commandText)
{
    auto command = CommandParser::parse(commandText);
    if (!command)
    {
        CommandResult result;
        result.success = false;
        result.message = "Failed to parse command: " + std::string(commandText);
        return result;
    }

    return command->execute(context_);
}

}

