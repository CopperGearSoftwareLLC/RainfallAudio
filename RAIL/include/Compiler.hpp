#pragma once

#include "RailCommons.hpp"
#include <string>
#include <vector>
#include <cstddef>
namespace Rainfall::RAIL
{
 
    struct CompileResult
    {
        bool success;
        std::vector<std::byte> output;
        std::string error;
        CompileError errorCode;
    };
    struct CompileOptions
    {
        Backend backend = Backend::INVALID;
        Optimization optimization = Optimization::None;
    };
    struct Module
    {
        std::string source;
    };
    CompileResult Compile(const Module& module, const CompileOptions& options);
}