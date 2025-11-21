#pragma once

#include <functional>
#include <string>
#include <vector>

namespace gshapes::io
{

class ICommandFileReader
{
public:
    virtual ~ICommandFileReader() = default;

    virtual std::vector<std::string> readCommands(const std::string& path) = 0;
};

} // namespace gshapes::io

