#pragma once

#include "core/Command.h"
#include "core/Geometry.h"

#include <array>
#include <memory>
#include <string>

namespace gshapes::core
{

class CreateTriangleCommand : public Command
{
public:
    CreateTriangleCommand(std::string name, const std::array<Point, 3>& points);
    CommandResult execute(CommandContext& context) override;

private:
    std::string name_;
    std::array<Point, 3> points_;
};

}

