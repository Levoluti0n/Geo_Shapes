#pragma once

#include "core/Command.h"

#include <memory>
#include <string>

namespace gshapes::core
{

class ConnectCommand : public Command
{
public:
    ConnectCommand(std::string objectName1, std::string objectName2);
    CommandResult execute(CommandContext& context) override;

private:
    std::string objectName1_;
    std::string objectName2_;
};

}

