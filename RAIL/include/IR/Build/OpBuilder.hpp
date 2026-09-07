#pragma once

#include "IR/Build/BuildCommons.hpp"
#include "IR/IRCommons.hpp"
#include <boost/multi_index/member.hpp>
#include <boost/multi_index/ordered_index.hpp>
#include <boost/multi_index_container.hpp>
#include <boost/optional.hpp>
#include <boost/uuid/random_generator.hpp>
#include <string>
namespace Rainfall::RAIL::Build
{
class OpBuilder
{
  public:
    ValueID DefineValue(const OpConstructContext &ctx, std::string_view name,
                        IRType type)
    {
        auto it = valuesByName.find(std::string(name));

        Built_Value::Definition definition{.instructionIndex = ctx.instructionIndex,
                                      .type = type};

        if (it == valuesByName.end())
        {
            Built_Value value{
                .id = uuid_generator(),
                .name = std::string(name),
                .definition = definition,
            };

            auto [inserted, success] =
                valuesByName.insert({value.name, std::move(value)});

            return inserted->second.id;
        }

        const ValueID id = it->second.id;

        if (it != valuesByName.end())
        {
            Built_Value &value = it->second;
            if (!value.definition)
            {
                // Value may have been created earlier by
                // UseValue().
                value.definition = definition;
            }
            else
            {
                value.duplicateDefinitions.push_back(definition);
            }
        }

        return id;
    }
    struct ValueUseResult
    {
        ValueID id;
        boost::optional<IRType> declaredType;
    };
    ValueUseResult UseValue(const OpConstructContext &ctx,
                            std::string_view name, IRTypeConstraint constraint)

    {
        auto it = valuesByName.find(std::string(name));

        Built_Value::Use use{.instructionIndex = ctx.instructionIndex,
                       .constraint = constraint};

        if (it == valuesByName.end())
        {
            // Uses a value not yet declared. eventually this will be an error
            Built_Value value{
                .id = uuid_generator(),
                .name = std::string(name),
                .definition = boost::none,
                .duplicateDefinitions = {},
                .uses = {use},
            };

            auto [inserted, success] =
                valuesByName.insert({value.name, std::move(value)});

            return ValueUseResult{.id = inserted->second.id,
                                  .declaredType = boost::none};
        }

        const ValueID id = it->second.id;

        valuesByName.at(it->first).uses.push_back(use);

        return ValueUseResult{
            .id = id,
            .declaredType =
                it->second.definition
                    ? boost::optional<IRType>{it->second.definition->type}
                    : boost::none};
    }

    EndpointID DefineEndpoint(const OpConstructContext &ctx,
                              std::string_view endPointName, IRType type)
    {

        Built_Endpoint endpoint{
            .id = uuid_generator(),
            .name = std::string(endPointName),
            .type = type,
            .instructionIndex = ctx.instructionIndex,
        };

        EndpointID id = endpoint.id;
        endpointsByName.emplace(endpoint.name, std::move(endpoint));

        return id;
    }

    void Release(std::unordered_map<std::string, Built_Value> &values,
                 std::unordered_map<std::string, Built_Endpoint> &endpointsMap)
    {
       values = std::move(valuesByName);
       endpointsMap = std::move(endpointsByName);
    }

  private:
    std::unordered_map<std::string, Built_Value> valuesByName;
    boost::uuids::random_generator uuid_generator =
        boost::uuids::random_generator();

    std::unordered_map<std::string, Built_Endpoint> endpointsByName;
};
} // namespace Rainfall::RAIL::Build