#include "core/ShapeModel.h"

#include <utility>

namespace gshapes::core
{

ShapeModel::ShapeModel(std::string name)
    : name_(std::move(name))
{
}

PolylineShapeModel::PolylineShapeModel(std::string name, std::vector<Point> vertices, ShapeType type)
    : ShapeModel(std::move(name))
    , vertices_(std::move(vertices))
    , type_(type)
{
}

Rect PolylineShapeModel::bounds() const noexcept
{
    return boundingRect(vertices_.begin(), vertices_.end());
}

Point PolylineShapeModel::center() const noexcept
{
    return core::center(bounds());
}

LineModel::LineModel(std::string name, Point a, Point b)
    : PolylineShapeModel(std::move(name), {a, b}, ShapeType::Line)
{
}

TriangleModel::TriangleModel(std::string name, const std::array<Point, 3>& points)
    : PolylineShapeModel(std::move(name), {points.begin(), points.end()}, ShapeType::Triangle)
{
}

RectangleModel::RectangleModel(std::string name, const std::array<Point, 4>& points)
    : PolylineShapeModel(std::move(name), {points.begin(), points.end()}, ShapeType::Rectangle)
{
}

SquareModel::SquareModel(std::string name, const std::array<Point, 4>& points)
    : PolylineShapeModel(std::move(name), {points.begin(), points.end()}, ShapeType::Square)
{
}

ConnectionModel::ConnectionModel(std::string name, Point first, Point second)
    : ShapeModel(std::move(name))
    , first_(first)
    , second_(second)
{
}

}

