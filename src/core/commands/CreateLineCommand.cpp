#include "core/commands/CreateLineCommand.h"

#include "core/CanvasState.h"
#include "core/CommandContext.h"
#include "core/ShapeModel.h"

namespace gshapes::core
{

CreateLineCommand::CreateLineCommand(std::string name, Point coord1, Point coord2)
    : name_(std::move(name))
    , coord1_(coord1)
    , coord2_(coord2)
{
}

CommandResult CreateLineCommand::execute(CommandContext& context)
{
    CommandResult result;
    auto shape = std::make_unique<LineModel>(name_, coord1_, coord2_);

    if (!context.canvas().shapes().addShape(std::move(shape)))
    {
        result.success = false;
        result.message = "Shape with name '" + name_ + "' already exists";
        return result;
    }

    result.success = true;
    result.message = "Created line '" + name_ + "'";
    return result;
}

}

