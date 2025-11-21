#include "ui/CanvasWidget.h"

#include "core/CanvasState.h"
#include "core/ShapeModel.h"
#include "core/ShapeRepository.h"

#include <QFont>
#include <QPainter>
#include <QPaintEvent>
#include <QPen>
#include <QPointF>
#include <QPolygonF>

#include <cmath>
#include <algorithm>

namespace gshapes::ui
{

namespace
{

QPointF worldToScreen(const core::Point& world, const QRect& viewport, const core::Rect& worldBounds)
{
    const double padding = 40.0;
    double worldWidth = worldBounds.right - worldBounds.left;
    double worldHeight = worldBounds.bottom - worldBounds.top;
    
    if (worldWidth <= 0.0) worldWidth = 100.0;
    if (worldHeight <= 0.0) worldHeight = 100.0;
    
    double scaleX = (viewport.width() - 2 * padding) / worldWidth;
    double scaleY = (viewport.height() - 2 * padding) / worldHeight;
    double scale = std::min(scaleX, scaleY);
    
    if (scale <= 0.0 || !std::isfinite(scale) || scale != scale) scale = 10.0;
    
    double screenX = padding + (world.x - worldBounds.left) * scale;
    double screenY = padding + (worldBounds.bottom - world.y) * scale;
    
    return QPointF(screenX, screenY);
}

core::Rect computeWorldBounds(const core::CanvasState& canvasState)
{
    core::Rect bounds{0, 0, 0, 0};
    bool first = true;
    
    canvasState.shapes().forEach([&](const core::ShapeModel& shape) {
        const auto shapeBounds = shape.bounds();
        if (first)
        {
            bounds = shapeBounds;
            first = false;
        }
        else
        {
            bounds.left = std::min(bounds.left, shapeBounds.left);
            bounds.top = std::min(bounds.top, shapeBounds.top);
            bounds.right = std::max(bounds.right, shapeBounds.right);
            bounds.bottom = std::max(bounds.bottom, shapeBounds.bottom);
        }
    });
    
    if (first)
    {
        bounds = core::Rect{-50, -50, 50, 50};
    }
    
    return bounds;
}

}

CanvasWidget::CanvasWidget(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(400, 400);
    setAutoFillBackground(true);
}

void CanvasWidget::setCanvasState(const core::CanvasState* state)
{
    canvasState_ = state;
    update();
}

void CanvasWidget::paintEvent(QPaintEvent* event)
{
    QWidget::paintEvent(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    painter.fillRect(event->rect(), palette().base());

    if (!canvasState_)
    {
        painter.setPen(QPen(QColor(0, 0, 0), 1));
        painter.drawText(rect(), Qt::AlignCenter, tr("Canvas"));
        return;
    }

    const QRect viewport = rect();
    const auto worldBounds = computeWorldBounds(*canvasState_);

    canvasState_->shapes().forEach([&](const core::ShapeModel& shape) {
        const auto shapeType = shape.type();

        if (shapeType == core::ShapeType::Line || shapeType == core::ShapeType::Connection)
        {
            QPen pen;
            if (shapeType == core::ShapeType::Connection)
            {
                pen = QPen(QColor(0, 0, 0), 1, Qt::DashLine);
            }
            else
            {
                pen = QPen(QColor(0, 0, 255), 2, Qt::SolidLine);
            }
            painter.setPen(pen);

            if (const auto* polyline = dynamic_cast<const core::PolylineShapeModel*>(&shape))
            {
                const auto& vertices = polyline->vertices();
                if (vertices.size() >= 2)
                {
                    QPointF p1 = worldToScreen(vertices[0], viewport, worldBounds);
                    QPointF p2 = worldToScreen(vertices[1], viewport, worldBounds);
                    painter.drawLine(p1, p2);
                }
            }
            else if (const auto* connection = dynamic_cast<const core::ConnectionModel*>(&shape))
            {
                QPointF p1 = worldToScreen(connection->first(), viewport, worldBounds);
                QPointF p2 = worldToScreen(connection->second(), viewport, worldBounds);
                painter.drawLine(p1, p2);
            }
        }
        else if (const auto* polyline = dynamic_cast<const core::PolylineShapeModel*>(&shape))
        {
            const auto& vertices = polyline->vertices();
            if (vertices.size() >= 3)
            {
                QPolygonF polygon;
                for (const auto& v : vertices)
                {
                    polygon << worldToScreen(v, viewport, worldBounds);
                }

                QPen pen(QColor(0, 0, 255), 2);
                QBrush brush(QColor(0, 0, 255, 100));
                painter.setPen(pen);
                painter.setBrush(brush);
                painter.drawPolygon(polygon);
            }
        }

        QPointF center = worldToScreen(shape.center(), viewport, worldBounds);
        painter.setPen(QPen(QColor(0, 0, 0), 1));
        painter.setFont(QFont("Arial", 8));
        painter.drawText(center + QPointF(5, -5), QString::fromStdString(shape.name()));
    });
}

}

