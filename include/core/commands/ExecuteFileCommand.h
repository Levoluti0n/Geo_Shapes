#pragma once

#include "core/Command.h"

#include <memory>
#include <string>

namespace gshapes::core
{

class ExecuteFileCommand : public Command
{
public:
    explicit ExecuteFileCommand(std::string filePath);
    CommandResult execute(CommandContext& context) override;

private:
    std::string filePath_;
};

}

