#pragma once

#include <algorithm>
#include <iterator>

namespace gshapes::core
{
struct Point
{
    double x{};
    double y{};
};

struct Rect
{
    double left{};
    double top{};
    double right{};
    double bottom{};

    double width() const noexcept { return right - left; }
    double height() const noexcept { return bottom - top; }
};

inline Rect makeBoundingRect(Point a, Point b) noexcept
{
    return Rect{
        std::min(a.x, b.x),
        std::min(a.y, b.y),
        std::max(a.x, b.x),
        std::max(a.y, b.y)};
}

inline Rect extend(const Rect& rect, Point p) noexcept
{
    return Rect{
        std::min(rect.left, p.x),
        std::min(rect.top, p.y),
        std::max(rect.right, p.x),
        std::max(rect.bottom, p.y)};
}

template <typename Iterator>
Rect boundingRect(Iterator begin, Iterator end) noexcept
{
    if (begin == end)
    {
        return Rect{};
    }

    Rect acc{begin->x, begin->y, begin->x, begin->y};
    for (auto it = std::next(begin); it != end; ++it)
    {
        acc = extend(acc, *it);
    }
    return acc;
}

inline Point center(const Rect& rect) noexcept
{
    return Point{
        rect.left + rect.width() / 2.0,
        rect.top + rect.height() / 2.0};
}

}

