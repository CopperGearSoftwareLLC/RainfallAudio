#pragma once

#include "IR/IRCommons.hpp"
#include "IR/OpCodes.hpp"
#include "Syntax/SyntaxCommons.hpp"
#include <boost/fusion/include/adapt_struct.hpp>
#include <boost/spirit/home/x3.hpp>
#include <boost/uuid/random_generator.hpp>
#include <execution>
#include <iostream>
#include <string_view>
#include <unordered_map>
namespace Rainfall::RAIL
{
class SyntaxParser
{
  public:
    SyntaxParser() = default;
    ~SyntaxParser() = default;

    struct ParseOutput
    {
        std::vector<OpVariant> ops;
        struct Value
        {
            ValueID id;
            IRType type;
            std::string name;
        };
        std::unordered_map<std::string, Value> values;
    };
    struct ParseIssue
    {
        std::size_t line;
        std::size_t column;
        std::string message;
    };
    struct ParseResult
    {
        std::vector<AST::Instruction> instructions;
        std::vector<ParseIssue> issues;
        bool Success() const { return issues.empty(); }
    };
    ParseResult Parse(const std::string_view src)
    {
        auto first = src.begin();
        auto last = src.end();

        using Iterator = decltype(first);
        using PositionCache = x3::position_cache<std::vector<Iterator>>;

        PositionCache positionCache(first, last);

        std::vector<AST::Instruction> instructions;

        auto grammar = x3::with<Grammar::position_cache_tag>(
            std::ref(positionCache))[*Grammar::instruction];

        bool success =
            x3::phrase_parse(first, last, grammar, x3::space, instructions);
        if (!success || first != last)
        {
            const auto offset = std::distance(src.begin(), first);

            std::size_t line = 1;
            std::size_t column = 1;

            for (auto it = src.begin(); it != first; ++it)
            {
                if (*it == '\n')
                {
                    ++line;
                    column = 1;
                }
                else
                {
                    ++column;
                }
            }

            std::cout << "Parsing stopped at " << line << ":" << column << '\n';
        }
        for (auto &instruction : instructions)
        {
            const auto range = positionCache.position_of(instruction);
            instruction.line = 1 + static_cast<std::size_t>(std::count(
                                       src.begin(), range.begin(), '\n'));
        }
        ParseResult result;
        std::copy(instructions.begin(), instructions.end(),
                  std::back_inserter(result.instructions));

        return result;
    }
    /* ParseOutput Parse2(const std::string_view input)
    {
        ParseOutput output;

        auto first = input.begin();
        auto last = input.end();

        std::vector<AST::Instruction> instructions;

        bool success = x3::phrase_parse(first, last, *Grammar::instruction,
                                        x3::space, instructions);

        if (!success || first != last)
            throw std::runtime_error("Failed to parse RAIL source");

        std::unordered_map<std::string, ParseOutput::Value> values;
        auto valueGenerator = boost::uuids::random_generator();
        auto GetOrAllocateValue =
            [&values, &valueGenerator](const std::string &name) -> ValueID
        {
            auto it = values.find(name);
            if (it != values.end())
                return it->second.id;
            ParseOutput::Value newValue;
            newValue.id = valueGenerator();
            newValue.name = name;
            values.emplace(name, newValue);
            return newValue.id;
        };
        auto GetIdentifier =
            [](const AST::Operand &operand) -> const std::string &
        {
            const auto *identifier = boost::get<AST::Identifier>(&operand);

            if (!identifier)
                throw std::runtime_error("Expected identifier");

            return identifier->value;
        };
        auto GetValueRef =
            [](const AST::Operand &operand) -> const std::string &
        {
            const auto *identifier = boost::get<AST::ValueRef>(&operand);

            if (!identifier)
                throw std::runtime_error("Expected value reference");

            return identifier->name;
        };
        auto GetString = [](const AST::Operand &operand) -> const std::string &
        {
            const auto *stringLiteral =
                boost::get<AST::StringLiteral>(&operand);

            if (!stringLiteral)
                throw std::runtime_error("Expected string literal");

            return stringLiteral->value;
        };
         for (const auto &instruction : instructions)
        {
            if (instruction.opcode == "OpParameter")
            {
                // %frequency = OpParameter real "frequency"

                if (!instruction.result)
                    throw std::runtime_error("OpParameter requires a result");

                ValueID result = GetOrAllocateValue(*instruction.result);

                IRType type = IRType::ParseType(
                    GetIdentifier(instruction.operands.at(0)));

                std::string parameterName =
                    GetString(instruction.operands.at(1));

                output.values.emplace(*instruction.result,
        values.at(*instruction.result));

                OpParameter opParameter;
                opParameter.ParameterName = parameterName;
                opParameter.result = result;
                opParameter.type = type;
                output.ops.emplace_back(opParameter);
            }
            else if (instruction.opcode == "OpExport")
            {
                // OpExport "audio" %signal

                std::string exportName = GetString(instruction.operands.at(0));

                const auto &valueName = GetValueRef(instruction.operands.at(1));

                auto it = output.values.find(valueName);

                if (it == output.values.end())
                    throw std::runtime_error("Unknown value: %" + valueName);

                OpExport opExport;
                opExport.ExportName = exportName;
                opExport.value = it->second;
                output.ops.emplace_back(opExport);
            }
            else
            {
                throw std::runtime_error("Unknown opcode: " +
                                         instruction.opcode);
            }
        }

        return output;
    } */

  private:
    void SyntaxCheck(std::span<const AST::Instruction> instructions) {}
};
}; // namespace Rainfall::RAIL