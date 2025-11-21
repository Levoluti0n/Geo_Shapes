#include "ui/UiCoordinator.h"

#include "core/CanvasState.h"
#include "core/Command.h"
#include "core/CommandExecutor.h"
#include "ui/CanvasWidget.h"
#include "ui/CommandConsoleWidget.h"
#include "ui/LogWidget.h"

namespace gshapes::ui
{

UiCoordinator::UiCoordinator(CanvasWidget& canvas,
                             CommandConsoleWidget& console,
                             LogWidget& log,
                             core::CanvasState& canvasState,
                             QObject* parent)
    : QObject(parent)
    , canvas_(canvas)
    , console_(console)
    , log_(log)
    , canvasState_(canvasState)
{
    canvas_.setCanvasState(&canvasState_);
    connect(&console_, &CommandConsoleWidget::commandSubmitted, this, &UiCoordinator::handleCommand);
}

void UiCoordinator::setExecutor(core::CommandExecutor* executor)
{
    executor_ = executor;
}

void UiCoordinator::handleCommand(const QString& text)
{
    if (!executor_)
    {
        log_.appendError(tr("Command executor not ready yet: \"%1\"").arg(text));
        return;
    }

    const auto utf8 = text.toUtf8();
    const auto result = executor_->execute(std::string_view(utf8.constData(), static_cast<std::size_t>(utf8.size())));
    if (result.success)
    {
        log_.appendInfo(QString::fromStdString(result.message));
    }
    else
    {
        log_.appendError(QString::fromStdString(result.message));
    }

    canvas_.update();
}

}

