#pragma once

#include "core/ShapeModel.h"

#include <functional>
#include <memory>
#include <optional>
#include <unordered_map>

namespace gshapes::core
{

class ShapeRepository
{
public:
    ShapeRepository() = default;

    bool addShape(std::unique_ptr<ShapeModel> shape);
    bool removeShape(const std::string& name);

    ShapeModel* find(const std::string& name);
    const ShapeModel* find(const std::string& name) const;

    void forEach(const std::function<void(const ShapeModel&)>& visitor) const;
    std::size_t size() const noexcept { return shapes_.size(); }

private:
    std::unordered_map<std::string, std::unique_ptr<ShapeModel>> shapes_;
};

}

