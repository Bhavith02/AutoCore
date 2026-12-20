#include "autocore/logger/Logger.hpp"

#include <iostream>

namespace autocore
{

void Logger::log(const std::string& message)
{
    std::cout << message << std::endl;
}

} // namespace autocore