#include "core/commands/CreateSquareCommand.h"

#include "core/CanvasState.h"
#include "core/CommandContext.h"
#include "core/ShapeModel.h"

#include <algorithm>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace gshapes::core
{

CreateSquareCommand::CreateSquareCommand(std::string name, const std::array<Point, 4>& points)
    : name_(std::move(name))
    , points_(points)
    , useDiagonal_(false)
{
}

CreateSquareCommand::CreateSquareCommand(std::string name, Point coord1, Point coord2)
    : name_(std::move(name))
    , useDiagonal_(true)
    , diagonal1_(coord1)
    , diagonal2_(coord2)
{
    
    double centerX = (coord1.x + coord2.x) / 2.0;
    double centerY = (coord1.y + coord2.y) / 2.0;
    
    double dx = coord1.x - centerX;
    double dy = coord1.y - centerY;
    double dxRotated = -dy;
    double dyRotated = dx;
    
    points_[0] = coord1;
    points_[1] = Point{centerX + dxRotated, centerY + dyRotated};
    points_[2] = coord2;
    points_[3] = Point{centerX - dxRotated, centerY - dyRotated};
}

CommandResult CreateSquareCommand::execute(CommandContext& context)
{
    CommandResult result;
    auto shape = std::make_unique<SquareModel>(name_, points_);

    if (!context.canvas().shapes().addShape(std::move(shape)))
    {
        result.success = false;
        result.message = "Shape with name '" + name_ + "' already exists";
        return result;
    }

    result.success = true;
    result.message = "Created square '" + name_ + "'";
    return result;
}

}

