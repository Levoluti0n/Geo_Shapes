#pragma once

#include <QMainWindow>

#include <memory>

namespace gshapes::core
{
class CanvasState;
class CommandExecutor;
}

namespace gshapes::io
{
class ICommandFileReader;
}

namespace gshapes::ui
{
class CanvasWidget;
class CommandConsoleWidget;
class LogWidget;
class UiCoordinator;
class QtLogSink;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private:
    void buildMenuBar();
    void buildUi();
    void setupCoordinator();

    std::unique_ptr<gshapes::core::CanvasState> canvasState_;
    std::unique_ptr<gshapes::core::CommandExecutor> executor_;
    std::unique_ptr<gshapes::ui::UiCoordinator> coordinator_;
    std::unique_ptr<gshapes::ui::QtLogSink> logSink_;
    std::unique_ptr<gshapes::io::ICommandFileReader> fileReader_;

    gshapes::ui::CanvasWidget* canvasWidget_{nullptr};
    gshapes::ui::CommandConsoleWidget* consoleWidget_{nullptr};
    gshapes::ui::LogWidget* logWidget_{nullptr};
};

