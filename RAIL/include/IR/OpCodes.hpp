#pragma once

#include "IR/IRCommons.hpp"
#include <boost/optional.hpp>
#include <boost/optional/detail/union_optional.hpp>

#include "IR/Build/OpBuilder.hpp"
#include "RailCommons.hpp"
#include "Syntax/SyntaxCommons.hpp"
namespace Rainfall::RAIL
{

template <std::size_t N> struct OpName
{
    char value[N];

    constexpr OpName(const char (&str)[N]) { std::copy_n(str, N, value); }

    constexpr operator std::string_view() const { return {value, N - 1}; }
};
template <OpName TName> struct OpBase
{
  public:
    virtual ~OpBase() = default;
    static constexpr std::string_view Name() { return TName; }
    virtual bool Construct(const OpConstructContext &context,
                           Build::OpBuilder &builder,
                           boost::optional<AST::ValueRef> result,
                           std::span<const AST::Operand> operands) = 0;
};
struct OpConstant : public OpBase<"OpConstant">
{
    ValueID result;

    bool Construct(const OpConstructContext &context, Build::OpBuilder &builder,
                   boost::optional<AST::ValueRef> result,
                   std::span<const AST::Operand> operands) override
    {
        return true;
    }
    void Construct(const OpConstructContext &context, Build::OpBuilder &builder,
                   boost::optional<AST::ValueRef> result,
                   std::span<const AST::Operand> operands) const
    {
    }
};
struct OpAdd : public OpBase<"OpAdd">
{
    ValueID result;
    ValueID lhs;
    ValueID rhs;

  public:
    bool Construct(const OpConstructContext &context, Build::OpBuilder &builder,
                   boost::optional<AST::ValueRef> result,
                   std::span<const AST::Operand> operands) override
    {
        return true;
    }
};
struct OpParameter : public OpBase<"OpParameter">
{
    std::string ParameterName;
    ValueID result;
    IRType type;

  public:
    bool Construct(const OpConstructContext &ctx, Build::OpBuilder &builder,
                   boost::optional<AST::ValueRef> result,
                   std::span<const AST::Operand> operands) override
    {
        bool success = operands.size() == 2;
        success = success && (operands[0].type() == typeid(IRType)) &&
                  (operands[1].type() == typeid(AST::StringLiteral)) &&
                  result.has_value();

        ParameterName = boost::get<AST::StringLiteral>(operands[1]).value;
        type = boost::get<IRType>(operands[0]);
        this->result = builder.DefineValue(ctx, result.value().name, type);
        return success;
    }
};
struct OpExport : public OpBase<"OpExport">
{
    std::string ExportName;
    ValueID value;
    EndpointID endpoint;

  public:
    bool Construct(const OpConstructContext &context, Build::OpBuilder &builder,
                   boost::optional<AST::ValueRef> result,
                   std::span<const AST::Operand> operands) override
    {
        if (result.has_value())
            return false;
        if (operands.size() != 2)
            return false;
        if (operands[0].type() != typeid(AST::StringLiteral))
            return false;
        if (operands[1].type() != typeid(AST::ValueRef))
            return false;

        ExportName = boost::get<AST::StringLiteral>(operands[0]).value;
        std::string_view valueRefName =
            boost::get<AST::ValueRef>(operands[1]).name;
        value = builder
                    .UseValue(
                        context, valueRefName,
                        IRTypeConstraint{
                            .kinds = IRTypeKindFlags::Scalar,
                            .elementTypes = IRScalarTypeFlags::AnyFloatingPoint,
                        })
                    .id;
        endpoint =
            builder.DefineEndpoint(context, ExportName,
                                   IRType{.kind = IRTypeKind::scalar,
                                          .elementType = IRScalarType::real});

        return true;
    }
};
using OpVariant = std::variant<OpConstant, OpAdd, OpParameter, OpExport>;

const static inline std::unordered_map<std::string_view, OpVariant> OpMap = {
    {OpConstant::Name(), OpConstant{}},
    {OpAdd::Name(), OpAdd{}},
    {OpParameter::Name(), OpParameter{}},
    {OpExport::Name(), OpExport{}}};
} // namespace Rainfall::RAIL