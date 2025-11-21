#include "core/commands/CreateRectangleCommand.h"

#include "core/CanvasState.h"
#include "core/CommandContext.h"
#include "core/ShapeModel.h"

#include <algorithm>

namespace gshapes::core
{

CreateRectangleCommand::CreateRectangleCommand(std::string name, const std::array<Point, 4>& points)
    : name_(std::move(name))
    , points_(points)
    , useDiagonal_(false)
{
}

CreateRectangleCommand::CreateRectangleCommand(std::string name, Point coord1, Point coord2)
    : name_(std::move(name))
    , useDiagonal_(true)
    , diagonal1_(coord1)
    , diagonal2_(coord2)
{
    double minX = std::min(coord1.x, coord2.x);
    double maxX = std::max(coord1.x, coord2.x);
    double minY = std::min(coord1.y, coord2.y);
    double maxY = std::max(coord1.y, coord2.y);
    
    points_[0] = Point{minX, minY};
    points_[1] = Point{maxX, minY};
    points_[2] = Point{maxX, maxY};
    points_[3] = Point{minX, maxY};
}

CommandResult CreateRectangleCommand::execute(CommandContext& context)
{
    CommandResult result;
    auto shape = std::make_unique<RectangleModel>(name_, points_);

    if (!context.canvas().shapes().addShape(std::move(shape)))
    {
        result.success = false;
        result.message = "Shape with name '" + name_ + "' already exists";
        return result;
    }

    result.success = true;
    result.message = "Created rectangle '" + name_ + "'";
    return result;
}

}

