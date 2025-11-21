#pragma once

#include <string_view>

namespace gshapes::common
{

class ILogSink
{
public:
    virtual ~ILogSink() = default;

    virtual void info(std::string_view message) = 0;
    virtual void error(std::string_view message) = 0;
};

}

