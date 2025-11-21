#pragma once

#include <QWidget>

namespace gshapes::core
{
class CanvasState;
}

namespace gshapes::ui
{

class CanvasWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CanvasWidget(QWidget* parent = nullptr);

    void setCanvasState(const core::CanvasState* state);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    const core::CanvasState* canvasState_{nullptr};
};

}

