#pragma once

#include "core/Geometry.h"

#include <array>
#include <string>
#include <vector>

namespace gshapes::core
{

enum class ShapeType
{
    Line,
    Triangle,
    Rectangle,
    Square,
    Connection
};

class ShapeModel
{
public:
    explicit ShapeModel(std::string name);
    virtual ~ShapeModel() = default;

    const std::string& name() const noexcept { return name_; }
    virtual ShapeType type() const noexcept = 0;
    virtual Rect bounds() const noexcept = 0;
    virtual Point center() const noexcept = 0;

protected:
    std::string name_;
};

class PolylineShapeModel : public ShapeModel
{
public:
    PolylineShapeModel(std::string name, std::vector<Point> vertices, ShapeType type);

    Rect bounds() const noexcept override;
    Point center() const noexcept override;
    ShapeType type() const noexcept override { return type_; }

    const std::vector<Point>& vertices() const noexcept { return vertices_; }

protected:
    std::vector<Point> vertices_;
    ShapeType type_;
};

class LineModel final : public PolylineShapeModel
{
public:
    LineModel(std::string name, Point a, Point b);
};

class TriangleModel final : public PolylineShapeModel
{
public:
    TriangleModel(std::string name, const std::array<Point, 3>& points);
};

class RectangleModel final : public PolylineShapeModel
{
public:
    RectangleModel(std::string name, const std::array<Point, 4>& points);
};

class SquareModel final : public PolylineShapeModel
{
public:
    SquareModel(std::string name, const std::array<Point, 4>& points);
};

class ConnectionModel final : public ShapeModel
{
public:
    ConnectionModel(std::string name, Point first, Point second);

    ShapeType type() const noexcept override { return ShapeType::Connection; }
    Rect bounds() const noexcept override { return makeBoundingRect(first_, second_); }
    Point center() const noexcept override { return core::center(bounds()); }

    Point first() const noexcept { return first_; }
    Point second() const noexcept { return second_; }

private:
    Point first_;
    Point second_;
};

}

