#pragma once

#include "IR/IRCommons.hpp"
#include <boost/optional.hpp>
#include <cstdint>
namespace Rainfall::RAIL::Build
{




struct Built_Value
{
    struct Definition
{
    uint64_t instructionIndex;
    IRType type;
};
    struct Use
{
    uint64_t instructionIndex;
    IRTypeConstraint constraint;
};
    ValueID id;
    std::string name;

    boost::optional<Definition> definition;
    std::vector<Definition> duplicateDefinitions;
    std::vector<Use> uses;
};
struct Built_Endpoint
{
    EndpointID id;
    std::string name;

    IRType type;
    uint64_t instructionIndex;
};
} // namespace Rainfall::RAIL::Build