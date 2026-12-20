#pragma once

#include <string>

namespace autocore
{

class Logger
{
public:
    static void log(const std::string& message);
};

} // namespace autocore