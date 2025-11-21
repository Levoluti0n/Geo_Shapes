#include "core/commands/CreateTriangleCommand.h"

#include "core/CanvasState.h"
#include "core/CommandContext.h"
#include "core/ShapeModel.h"

namespace gshapes::core
{

CreateTriangleCommand::CreateTriangleCommand(std::string name, const std::array<Point, 3>& points)
    : name_(std::move(name))
    , points_(points)
{
}

CommandResult CreateTriangleCommand::execute(CommandContext& context)
{
    CommandResult result;
    auto shape = std::make_unique<TriangleModel>(name_, points_);

    if (!context.canvas().shapes().addShape(std::move(shape)))
    {
        result.success = false;
        result.message = "Shape with name '" + name_ + "' already exists";
        return result;
    }

    result.success = true;
    result.message = "Created triangle '" + name_ + "'";
    return result;
}

}

