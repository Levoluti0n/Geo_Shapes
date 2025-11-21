#pragma once

#include "core/Command.h"
#include "core/Geometry.h"

#include <memory>
#include <string>

namespace gshapes::core
{

class CreateLineCommand : public Command
{
public:
    CreateLineCommand(std::string name, Point coord1, Point coord2);
    CommandResult execute(CommandContext& context) override;

private:
    std::string name_;
    Point coord1_;
    Point coord2_;
};

}

