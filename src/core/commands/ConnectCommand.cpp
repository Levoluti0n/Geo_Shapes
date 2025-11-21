#include "core/commands/ConnectCommand.h"

#include "core/CanvasState.h"
#include "core/CommandContext.h"
#include "core/ShapeModel.h"

namespace gshapes::core
{

ConnectCommand::ConnectCommand(std::string objectName1, std::string objectName2)
    : objectName1_(std::move(objectName1))
    , objectName2_(std::move(objectName2))
{
}

CommandResult ConnectCommand::execute(CommandContext& context)
{
    CommandResult result;

    const auto* shape1 = context.canvas().shapes().find(objectName1_);
    const auto* shape2 = context.canvas().shapes().find(objectName2_);

    if (!shape1)
    {
        result.success = false;
        result.message = "Shape '" + objectName1_ + "' not found";
        return result;
    }

    if (!shape2)
    {
        result.success = false;
        result.message = "Shape '" + objectName2_ + "' not found";
        return result;
    }

    Point center1 = shape1->center();
    Point center2 = shape2->center();

    std::string connectionName = objectName1_ + "_to_" + objectName2_;
    auto connection = std::make_unique<ConnectionModel>(connectionName, center1, center2);

    if (!context.canvas().shapes().addShape(std::move(connection)))
    {
        result.success = false;
        result.message = "Connection '" + connectionName + "' already exists";
        return result;
    }

    result.success = true;
    result.message = "Connected '" + objectName1_ + "' to '" + objectName2_ + "'";
    return result;
}

}

