#pragma once

#include "RailCommons.hpp"
#include <unordered_map>
namespace Rainfall::RAIL{

    using RuntimeValue = float;
    class ReferenceContext
    {
        std::unordered_map<ValueID, RuntimeValue> values;
        std::unordered_map<ParameterID, RuntimeValue> parameters;
    };
}