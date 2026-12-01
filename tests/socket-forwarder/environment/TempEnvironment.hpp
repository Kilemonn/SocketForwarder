#pragma once

#include <cstdlib>
#include <string>
#include <unordered_map>

class TemporaryEnvironment
{
private:
    std::unordered_map<std::string, std::string> properties;

public:
    TemporaryEnvironment(std::unordered_map<std::string, std::string> properties): properties(properties)
    {
        for (auto& [key, value] : properties)
        {
            ::setenv(key.c_str(), value.c_str(), 1);
        }
    }

    TemporaryEnvironment(std::initializer_list<std::unordered_map<std::string, std::string>::value_type> properties) : properties(properties)
    {
        for (auto& [key, value] : properties)
        {
            ::setenv(key.c_str(), value.c_str(), 1);
        }
    }

    // Prevent copying (prevents double-restore in destructor)
    TemporaryEnvironment(const TemporaryEnvironment&) = delete;
    TemporaryEnvironment& operator=(const TemporaryEnvironment&) = delete;

    // Forbid moving (keeps RAII strictly tied to the local scope)
    TemporaryEnvironment(TemporaryEnvironment&&) = delete;
    TemporaryEnvironment& operator=(TemporaryEnvironment&&) = delete;

    ~TemporaryEnvironment()
    {
        for (auto& [key, value] : properties)
        {
            ::unsetenv(key.c_str());
        }
    }
};
