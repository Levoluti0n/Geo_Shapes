#pragma once

#include "core/Command.h"
#include "core/Geometry.h"

#include <array>
#include <memory>
#include <string>
#include <vector>

namespace gshapes::core
{

class CreateRectangleCommand : public Command
{
public:
    CreateRectangleCommand(std::string name, const std::array<Point, 4>& points);
    CreateRectangleCommand(std::string name, Point coord1, Point coord2);
    CommandResult execute(CommandContext& context) override;

private:
    std::string name_;
    std::array<Point, 4> points_;
    bool useDiagonal_{false};
    Point diagonal1_;
    Point diagonal2_;
};

}

