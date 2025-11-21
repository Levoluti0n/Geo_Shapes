#include "io/FileCommandReader.h"

#include <algorithm>
#include <fstream>

namespace gshapes::io
{

std::vector<std::string> FileCommandReader::readCommands(const std::string& path)
{
    std::vector<std::string> commands;
    std::ifstream file(path);
    if (!file.is_open())
    {
        return commands;
    }

    std::string line;
    while (std::getline(file, line))
    {
        line.erase(0, line.find_first_not_of(" \t\n\r\f\v"));
        auto lastNonSpace = line.find_last_not_of(" \t\n\r\f\v");
        if (lastNonSpace != std::string::npos)
        {
            line.erase(lastNonSpace + 1);
        }
        else
        {
            line.clear();
        }

        if (!line.empty())
        {
            commands.push_back(std::move(line));
        }
    }

    return commands;
}

}

