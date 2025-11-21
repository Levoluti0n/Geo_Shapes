#include "core/ShapeRepository.h"

#include <utility>

namespace gshapes::core
{

bool ShapeRepository::addShape(std::unique_ptr<ShapeModel> shape)
{
    if (!shape)
    {
        return false;
    }
    const auto name = shape->name();
    auto [it, inserted] = shapes_.emplace(name, nullptr);
    if (!inserted)
    {
        return false;
    }
    it->second = std::move(shape);
    return true;
}

bool ShapeRepository::removeShape(const std::string& name)
{
    return shapes_.erase(name) > 0;
}

ShapeModel* ShapeRepository::find(const std::string& name)
{
    if (auto it = shapes_.find(name); it != shapes_.end())
    {
        return it->second.get();
    }
    return nullptr;
}

const ShapeModel* ShapeRepository::find(const std::string& name) const
{
    if (auto it = shapes_.find(name); it != shapes_.end())
    {
        return it->second.get();
    }
    return nullptr;
}

void ShapeRepository::forEach(const std::function<void(const ShapeModel&)>& visitor) const
{
    for (const auto& [_, shape] : shapes_)
    {
        visitor(*shape);
    }
}

}

