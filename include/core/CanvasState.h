#pragma once

#include "core/ShapeRepository.h"

namespace gshapes::core
{

class CanvasState
{
public:
    ShapeRepository& shapes() noexcept { return shapes_; }
    const ShapeRepository& shapes() const noexcept { return shapes_; }

private:
    ShapeRepository shapes_;
};

}

