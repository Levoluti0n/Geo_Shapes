#include "core/commands/ExecuteFileCommand.h"

#include "core/CommandContext.h"
#include "core/CommandExecutor.h"
#include "core/CommandParser.h"
#include "io/ICommandFileReader.h"

namespace gshapes::core
{

ExecuteFileCommand::ExecuteFileCommand(std::string filePath)
    : filePath_(std::move(filePath))
{
}

CommandResult ExecuteFileCommand::execute(CommandContext& context)
{
    CommandResult result;

    auto commands = context.fileReader().readCommands(filePath_);
    if (commands.empty())
    {
        result.success = false;
        result.message = "Failed to read file: " + filePath_;
        return result;
    }

    CommandExecutor executor(context.canvas(), context.log(), context.fileReader());

    int successCount = 0;
    int failCount = 0;

    for (const auto& cmd : commands)
    {
        auto cmdResult = executor.execute(cmd);
        if (cmdResult.success)
        {
            ++successCount;
        }
        else
        {
            ++failCount;
        }
    }

    result.success = (failCount == 0);
    result.message = "Executed " + std::to_string(commands.size()) + " commands: " + std::to_string(successCount) + " succeeded, " + std::to_string(failCount) + " failed";
    return result;
}

}

