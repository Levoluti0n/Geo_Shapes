#pragma once

#include "core/Command.h"
#include "core/Geometry.h"

#include <array>
#include <memory>
#include <string>

namespace gshapes::core
{

class CreateSquareCommand : public Command
{
public:
    CreateSquareCommand(std::string name, const std::array<Point, 4>& points);
    CreateSquareCommand(std::string name, Point coord1, Point coord2);
    CommandResult execute(CommandContext& context) override;

private:
    std::string name_;
    std::array<Point, 4> points_;
    bool useDiagonal_{false};
    Point diagonal1_;
    Point diagonal2_;
};

}

