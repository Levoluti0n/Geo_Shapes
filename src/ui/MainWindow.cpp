#include "ui/MainWindow.h"

#include "core/CanvasState.h"
#include "core/CommandExecutor.h"
#include "io/FileCommandReader.h"
#include "ui/CanvasWidget.h"
#include "ui/CommandConsoleWidget.h"
#include "ui/LogWidget.h"
#include "ui/UiCoordinator.h"

#include <QAction>
#include <QKeySequence>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QWidget>

using namespace gshapes;

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , canvasState_(std::make_unique<core::CanvasState>())
{
    setWindowTitle(tr("GShapes – Geometric Command Drawer"));
    buildMenuBar();
    buildUi();
    setupCoordinator();
}

MainWindow::~MainWindow() = default;

void MainWindow::buildMenuBar()
{
    auto* fileMenu = menuBar()->addMenu(tr("File"));
    auto* helpMenu = menuBar()->addMenu(tr("Help"));
    
    auto* exitAction = fileMenu->addAction(tr("Exit"));
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    
    auto* aboutAction = helpMenu->addAction(tr("About"));
    connect(aboutAction, &QAction::triggered, this, [this]() {
        QMessageBox::about(this, tr("About GShapes"),
            tr("GShapes - Geometric Command Drawer\n\n"
               "Version 0.1.0\n\n"
               "A Qt-based application for drawing geometric shapes using command-line inputs."));
    });
}

void MainWindow::buildUi()
{
    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    canvasWidget_ = new ui::CanvasWidget(central);
    logWidget_ = new ui::LogWidget(central); 
    consoleWidget_ = new ui::CommandConsoleWidget(central);

    layout->addWidget(canvasWidget_, 3);
    layout->addWidget(logWidget_, 2);
    layout->addWidget(consoleWidget_, 0);

    setCentralWidget(central);
}

void MainWindow::setupCoordinator()
{
    coordinator_ = std::make_unique<ui::UiCoordinator>(*canvasWidget_, *consoleWidget_, *logWidget_, *canvasState_);
    logSink_ = std::make_unique<ui::QtLogSink>(*logWidget_);
    fileReader_ = std::make_unique<io::FileCommandReader>();
    executor_ = std::make_unique<core::CommandExecutor>(*canvasState_, *logSink_, *fileReader_);
    coordinator_->setExecutor(executor_.get());

    logWidget_->appendInfo(tr("UI initialized. Ready to accept commands."));
}

