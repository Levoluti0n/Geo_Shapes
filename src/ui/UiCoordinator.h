#pragma once

#include <QObject>

namespace gshapes::core
{
class CanvasState;
class CommandExecutor;
}

namespace gshapes::ui
{
class CanvasWidget;
class CommandConsoleWidget;
class LogWidget;
class QtLogSink;

class UiCoordinator : public QObject
{
    Q_OBJECT
public:
    UiCoordinator(CanvasWidget& canvas,
                  CommandConsoleWidget& console,
                  LogWidget& log,
                  core::CanvasState& canvasState,
                  QObject* parent = nullptr);

    void setExecutor(core::CommandExecutor* executor);

private slots:
    void handleCommand(const QString& text);

private:
    CanvasWidget& canvas_;
    CommandConsoleWidget& console_;
    LogWidget& log_;
    core::CanvasState& canvasState_;
    core::CommandExecutor* executor_{nullptr};
};

}

