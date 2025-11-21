#include "core/CommandParser.h"

#include "core/commands/ConnectCommand.h"
#include "core/commands/CreateLineCommand.h"
#include "core/commands/CreateRectangleCommand.h"
#include "core/commands/CreateSquareCommand.h"
#include "core/commands/CreateTriangleCommand.h"
#include "core/commands/ExecuteFileCommand.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <optional>
#include <sstream>
#include <string>

namespace gshapes::core
{

std::vector<CommandParser::Token> CommandParser::tokenize(std::string_view input)
{
    std::vector<Token> tokens;
    std::string_view remaining = trim(input);

    while (!remaining.empty())
    {
        if (remaining[0] == '-')
        {
            auto end = remaining.find_first_of(" \t\n", 1);
            if (end == std::string_view::npos)
            {
                end = remaining.size();
            }
            tokens.push_back({remaining.substr(0, end), Token::Flag});
            remaining = trim(remaining.substr(end));
        }
        else if (remaining[0] == '{')
        {
            auto end = remaining.find('}', 1);
            if (end == std::string_view::npos)
            {
                break;
            }
            auto value = remaining.substr(1, end - 1);
            tokens.push_back({value, Token::Value});
            remaining = trim(remaining.substr(end + 1));
        }
        else
        {
            auto end = remaining.find_first_of(" \t\n");
            if (end == std::string_view::npos)
            {
                end = remaining.size();
            }
            tokens.push_back({remaining.substr(0, end), Token::Command});
            remaining = trim(remaining.substr(end));
        }
    }

    return tokens;
}

bool CommandParser::parsePoint(std::string_view text, Point& out)
{
    auto parts = split(text, ',');
    if (parts.size() != 2)
    {
        return false;
    }

    std::string xStr(parts[0]);
    std::string yStr(parts[1]);
    xStr.erase(std::remove_if(xStr.begin(), xStr.end(), ::isspace), xStr.end());
    yStr.erase(std::remove_if(yStr.begin(), yStr.end(), ::isspace), yStr.end());

    try
    {
        out.x = std::stod(xStr);
        out.y = std::stod(yStr);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

std::string_view CommandParser::trim(std::string_view s)
{
    auto start = s.find_first_not_of(" \t\n");
    if (start == std::string_view::npos)
    {
        return {};
    }
    auto end = s.find_last_not_of(" \t\n");
    return s.substr(start, end - start + 1);
}

std::vector<std::string_view> CommandParser::split(std::string_view s, char delimiter)
{
    std::vector<std::string_view> result;
    std::size_t start = 0;
    while (start < s.size())
    {
        auto pos = s.find(delimiter, start);
        if (pos == std::string_view::npos)
        {
            result.push_back(s.substr(start));
            break;
        }
        result.push_back(s.substr(start, pos - start));
        start = pos + 1;
    }
    return result;
}

std::unique_ptr<Command> CommandParser::parse(std::string_view input)
{
    auto tokens = tokenize(input);
    if (tokens.empty())
    {
        return nullptr;
    }

    if (tokens[0].type != Token::Command)
    {
        return nullptr;
    }

    std::string commandName(tokens[0].value);
    std::size_t i = 1;

    auto getValue = [&](const std::string& flagName) -> std::optional<std::string_view> {
        if (i >= tokens.size() || tokens[i].type != Token::Flag)
        {
            return std::nullopt;
        }
        if (tokens[i].value != flagName)
        {
            return std::nullopt;
        }
        ++i;
        if (i >= tokens.size())
        {
            return std::nullopt;
        }
        if (tokens[i].type == Token::Value || tokens[i].type == Token::Command)
        {
            return tokens[i++].value;
        }
        return std::nullopt;
    };

    if (commandName == "create_line")
    {
        auto nameOpt = getValue("-name");
        auto coord1Opt = getValue("-coord_1");
        auto coord2Opt = getValue("-coord_2");

        if (!nameOpt || !coord1Opt || !coord2Opt)
        {
            return nullptr;
        }

        Point p1, p2;
        if (!parsePoint(*coord1Opt, p1) || !parsePoint(*coord2Opt, p2))
        {
            return nullptr;
        }

        return std::make_unique<CreateLineCommand>(std::string(*nameOpt), p1, p2);
    }
    else if (commandName == "create_triangle")
    {
        auto nameOpt = getValue("-name");
        auto coord1Opt = getValue("-coord_1");
        auto coord2Opt = getValue("-coord_2");
        auto coord3Opt = getValue("-coord_3");

        if (!nameOpt || !coord1Opt || !coord2Opt || !coord3Opt)
        {
            return nullptr;
        }

        Point p1, p2, p3;
        if (!parsePoint(*coord1Opt, p1) || !parsePoint(*coord2Opt, p2) || !parsePoint(*coord3Opt, p3))
        {
            return nullptr;
        }

        return std::make_unique<CreateTriangleCommand>(std::string(*nameOpt), std::array<Point, 3>{p1, p2, p3});
    }
    else if (commandName == "create_rectangle")
    {
        auto nameOpt = getValue("-name");
        if (!nameOpt)
        {
            return nullptr;
        }

        auto coord1Opt = getValue("-coord_1");
        auto coord2Opt = getValue("-coord_2");
        auto coord3Opt = getValue("-coord_3");
        auto coord4Opt = getValue("-coord_4");

        if (coord1Opt && coord2Opt && coord3Opt && coord4Opt)
        {
            Point p1, p2, p3, p4;
            if (!parsePoint(*coord1Opt, p1) || !parsePoint(*coord2Opt, p2) || !parsePoint(*coord3Opt, p3) || !parsePoint(*coord4Opt, p4))
            {
                return nullptr;
            }
            return std::make_unique<CreateRectangleCommand>(std::string(*nameOpt), std::array<Point, 4>{p1, p2, p3, p4});
        }
        else if (coord1Opt && coord2Opt)
        {
            Point p1, p2;
            if (!parsePoint(*coord1Opt, p1) || !parsePoint(*coord2Opt, p2))
            {
                return nullptr;
            }
            return std::make_unique<CreateRectangleCommand>(std::string(*nameOpt), p1, p2);
        }

        return nullptr;
    }
    else if (commandName == "create_square")
    {
        auto nameOpt = getValue("-name");
        if (!nameOpt)
        {
            return nullptr;
        }

        auto coord1Opt = getValue("-coord_1");
        auto coord2Opt = getValue("-coord_2");
        auto coord3Opt = getValue("-coord_3");
        auto coord4Opt = getValue("-coord_4");

        if (coord1Opt && coord2Opt && coord3Opt && coord4Opt)
        {
            Point p1, p2, p3, p4;
            if (!parsePoint(*coord1Opt, p1) || !parsePoint(*coord2Opt, p2) || !parsePoint(*coord3Opt, p3) || !parsePoint(*coord4Opt, p4))
            {
                return nullptr;
            }
            return std::make_unique<CreateSquareCommand>(std::string(*nameOpt), std::array<Point, 4>{p1, p2, p3, p4});
        }
        else if (coord1Opt && coord2Opt)
        {
            Point p1, p2;
            if (!parsePoint(*coord1Opt, p1) || !parsePoint(*coord2Opt, p2))
            {
                return nullptr;
            }
            return std::make_unique<CreateSquareCommand>(std::string(*nameOpt), p1, p2);
        }

        return nullptr;
    }
    else if (commandName == "connect")
    {
        auto obj1Opt = getValue("-object_name_1");
        auto obj2Opt = getValue("-object_name_2");

        if (!obj1Opt || !obj2Opt)
        {
            return nullptr;
        }


        return std::make_unique<ConnectCommand>(std::string(*obj1Opt), std::string(*obj2Opt));
    }
    else if (commandName == "execute_file")
    {
        auto pathOpt = getValue("-file_path");
        if (!pathOpt)
        {
            return nullptr;
        }

        return std::make_unique<ExecuteFileCommand>(std::string(*pathOpt));
    }

    return nullptr;
}

}

