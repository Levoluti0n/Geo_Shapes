#pragma once

#include <string>

namespace gshapes::core
{

class CommandContext;

struct CommandResult
{
    bool success{false};
    std::string message;
};

class Command
{
public:
    virtual ~Command() = default;
    virtual CommandResult execute(CommandContext& context) = 0;
};

}

