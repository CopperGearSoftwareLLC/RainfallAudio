#pragma once

#include <string>
#include <boost/uuid.hpp>
namespace Rainfall::RAIL
{
    enum class Backend
    {
        INVALID = 0,
        CUDA,
        SPIRV,
        LLVM,
        DSP
    };

    enum class Optimization
    {
        None = 0,
        O1 = 1,
        O2 = 2,
        O3 = 3,
        
    };
    enum class CompileError
    {
        None = 0,
        Syntax = 1,
        Semantic = 2,
        Internal = 3
    };
}