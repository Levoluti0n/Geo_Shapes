#pragma once

#include "core/Command.h"
#include "core/Geometry.h"

#include <memory>
#include <string_view>
#include <vector>

namespace gshapes::core
{

class CommandParser
{
public:
    struct Token
    {
        std::string_view value;
        enum Type
        {
            Command,
            Flag,
            Value
        } type;
    };

    static std::vector<Token> tokenize(std::string_view input);
    static std::unique_ptr<Command> parse(std::string_view input);

private:
    static bool parsePoint(std::string_view text, Point& out);
    static std::string_view trim(std::string_view s);
    static std::vector<std::string_view> split(std::string_view s, char delimiter);
};

}

