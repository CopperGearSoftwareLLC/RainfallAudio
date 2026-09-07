#pragma once

#include "IR/IRCommons.hpp"

#include <boost/fusion/include/adapt_struct.hpp>
#include <boost/optional.hpp>
#include <boost/spirit/home/x3.hpp>
#include <boost/spirit/home/x3/support/ast/position_tagged.hpp>
#include <boost/spirit/home/x3/support/utility/error_reporting.hpp>

#include <cstddef>
#include <functional>
#include <iterator>
#include <string>
#include <string_view>
#include <vector>

namespace Rainfall::RAIL
{

namespace x3 = boost::spirit::x3;

namespace AST
{

struct ValueRef
{
    std::string name;
};

struct Identifier
{
    std::string value;
};

struct StringLiteral
{
    std::string value;
};

using Operand =
    boost::variant<ValueRef, Identifier, StringLiteral, IRType>;

struct Instruction : x3::position_tagged
{
    boost::optional<ValueRef> result;
    std::string opcode;
    std::vector<Operand> operands;

    std::size_t line = 0;
};

} // namespace AST

} // namespace Rainfall::RAIL


BOOST_FUSION_ADAPT_STRUCT(
    Rainfall::RAIL::AST::ValueRef,
    name
)

BOOST_FUSION_ADAPT_STRUCT(
    Rainfall::RAIL::AST::Instruction,
    result,
    opcode,
    operands
)

BOOST_FUSION_ADAPT_STRUCT(
    Rainfall::RAIL::AST::StringLiteral,
    value
)

BOOST_FUSION_ADAPT_STRUCT(
    Rainfall::RAIL::AST::Identifier,
    value
)


namespace Rainfall::RAIL::Grammar
{

namespace x3 = boost::spirit::x3;


// Used to inject the position cache into the parser context.
struct position_cache_tag;


// Adds source-position information to any x3::position_tagged AST node.
struct annotate_position
{
    template <typename T, typename Iterator, typename Context>
    void on_success(
        const Iterator& first,
        const Iterator& last,
        T& ast,
        const Context& context)
    {
        auto& positionCache =
            x3::get<position_cache_tag>(context).get();

        positionCache.annotate(ast, first, last);
    }
};


// Rule tags

struct identifier_class;
struct value_ref_class;
struct ir_type_class;
struct string_literal_class;
struct bare_identifier_class;
struct operand_class;

// This rule gets source-position annotation.
struct instruction_class : annotate_position {};


// Rules

x3::rule<identifier_class, std::string> const identifier =
    "identifier";

x3::rule<value_ref_class, AST::ValueRef> const value_ref =
    "value_ref";

x3::rule<ir_type_class, IRType> const ir_type =
    "ir_type";

x3::rule<string_literal_class, AST::StringLiteral> const string_literal =
    "string_literal";

x3::rule<bare_identifier_class, AST::Identifier> const bare_identifier =
    "bare_identifier";

x3::rule<operand_class, AST::Operand> const operand =
    "operand";

x3::rule<instruction_class, AST::Instruction> const instruction =
    "instruction";


// Definitions

auto const identifier_def =
    x3::lexeme[
        (x3::alpha | x3::char_('_'))
        >>
        *(x3::alnum | x3::char_('_'))
    ];


auto const value_ref_def =
    (x3::lit('%') >> identifier)
    [
        ([](auto& ctx)
        {
            x3::_val(ctx).name = x3::_attr(ctx);
        })
    ];


auto const string_literal_def =
    x3::raw[
        x3::lexeme[
            '"' >> *(x3::char_ - '"') >> '"'
        ]
    ]
    [
        ([](auto& ctx)
        {
            const auto& range = x3::_attr(ctx);

            // Skip surrounding quotes.
            x3::_val(ctx).value =
                std::string(
                    std::next(range.begin()),
                    std::prev(range.end()));
        })
    ];


auto const bare_identifier_def =
    identifier;


auto const ir_type_def =
    identifier
    [
        ([](auto& ctx)
        {
            const std::string& name = x3::_attr(ctx);

            if (!IRType::IsValidType(name))
            {
                x3::_pass(ctx) = false;
                return;
            }

            x3::_val(ctx) =
                IRType::ParseType(name);
        })
    ];


auto const operand_def =
      value_ref
    | string_literal
    | ir_type
    | bare_identifier;


auto const instruction_def =
       -(value_ref >> x3::lit('='))
    >> identifier
    >> *operand
    >> x3::lit(';');


BOOST_SPIRIT_DEFINE(
    identifier,
    value_ref,
    string_literal,
    ir_type,
    bare_identifier,
    operand,
    instruction
)

} // namespace Rainfall::RAIL::Grammar