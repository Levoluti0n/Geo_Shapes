#pragma once

#include "io/ICommandFileReader.h"

namespace gshapes::io
{

class FileCommandReader : public ICommandFileReader
{
public:
    std::vector<std::string> readCommands(const std::string& path) override;
};

} // namespace gshapes::io

