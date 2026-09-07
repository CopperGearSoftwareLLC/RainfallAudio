#pragma once

#include "IR/Build/BuildCommons.hpp"
#include "IR/Build/OpBuilder.hpp"
#include "IR/IRCommons.hpp"
#include "IR/OpCodes.hpp"
#include "Syntax/SyntaxCommons.hpp"
#include <algorithm>
#include <boost/multi_index/member.hpp>
#include <boost/multi_index/ordered_index.hpp>
#include <boost/multi_index/tag.hpp>
#include <boost/multi_index_container.hpp>
namespace Rainfall::RAIL
{
class Program
{
    std::unordered_map<std::string, Build::Built_Value> valuesByName;
    struct EndPointWrapper
    {
        Build::Built_Endpoint endpoint;
        bool enabled = true;
    };
    std::unordered_map<std::string, EndPointWrapper> endpointsByName;
std::vector<OpVariant> ops;
  public:

    struct CompileIssue
    {
        std::string message;
    };
    struct CompileResult
    {
    };
    void Build(std::span<const AST::Instruction> ast)
    {
        Build::OpBuilder builder;
        for (size_t i = 0; i < ast.size(); ++i)
        {
            const auto &instruction = ast[i];

            if (OpMap.contains(instruction.opcode) == false)
            {
                throw std::runtime_error("Unknown opcode: " +
                                         std::string(instruction.opcode));
            }
            OpVariant opv = OpMap.at(instruction.opcode);
            OpConstructContext context{.instructionIndex = i,
                                       .lineIndex = instruction.line};
            bool validationResult = std::visit(
                [&](auto &&op)
                {
                    return op.Construct(context, builder, instruction.result,
                                        instruction.operands);
                },
                opv);
            if (!validationResult)
            {
                throw std::runtime_error("Validation failed for opcode: " +
                                         std::string(instruction.opcode));
            }
            ops.push_back(std::move(opv));
        }
        std::unordered_map<std::string, Build::Built_Endpoint> _endpointsByName;
        builder.Release(valuesByName, _endpointsByName);

        for (const auto &pair : _endpointsByName)
        {
           EndPointWrapper wrapper{.endpoint = pair.second, .enabled = true};
           endpointsByName.emplace(pair.first, std::move(wrapper));
        }
    }

    bool SetEndpointEnabled(std::string_view name, bool enabled) {
        auto it = endpointsByName.find(std::string(name));
        if (it == endpointsByName.end())
        {
            throw std::runtime_error("Endpoint not found: " + std::string(name));
        }

        it->second.enabled = enabled;
        return true;
    }

    bool IsEndpointEnabled(std::string_view name) const {
        auto it = endpointsByName.find(std::string(name));
        if (it == endpointsByName.end())
        {
            throw std::runtime_error("Endpoint not found: " + std::string(name));
        }

        return it->second.enabled;
    }

    void EnableAllEndpoints() {
        for (auto &pair : endpointsByName) {
            pair.second.enabled = true;
        }
    }

    void DisableAllEndpoints() {
        for (auto &pair : endpointsByName) {
            pair.second.enabled = false;
        }
    }

    std::vector<Build::Built_Endpoint> GetEndpoints() const
    {
        std::vector<Build::Built_Endpoint> endpoints;
        for (const auto &pair : endpointsByName)
        {
            endpoints.push_back(pair.second.endpoint);
        }

        return endpoints;
    }

    // Export already-built IR to backend.
    template <typename Backend> void Export(Backend &backend) const;

  private:
    /*     struct EndpointByIDTag
        {
        };
        struct EndpointByNameTag
        {
        };
        boost::multi_index_container<
            Build::Built_Endpoint,
            boost::multi_index::indexed_by<
                boost::multi_index::ordered_unique<
                    boost::multi_index::tag<EndpointByIDTag>,
                    boost::multi_index::member<Build::Built_Endpoint,
       EndpointID, &Build::Built_Endpoint::id>>,
                boost::multi_index::ordered_unique<
                    boost::multi_index::tag<EndpointByNameTag>,
                    boost::multi_index::member<Build::Built_Endpoint,
       std::string, &Build::Built_Endpoint::name>>>> endpoints;
        std::unordered_map<EndpointID, bool> endpointEnabled; */
};

} // namespace Rainfall::RAIL