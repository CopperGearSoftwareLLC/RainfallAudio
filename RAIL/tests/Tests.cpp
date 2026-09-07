
#include "Compiler.hpp"
#include "IR/Build/BuildCommons.hpp"
#include "IR/IRCommons.hpp"
#include "IR/Program.hpp"
#include "Syntax/SyntaxParser.hpp"
#include <boost/describe/enumerators.hpp>
#include <boost/mp11/function.hpp>
#include <boost/variant/get.hpp>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <variant>
int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST(IRType, StringParse)
{
    using namespace Rainfall::RAIL;

    boost::mp11::mp_for_each<boost::describe::describe_enumerators<IRTypeKind>>(
        [](auto kindDesc)
        {
            using Kind = decltype(kindDesc);
            IRTypeKind kind = Kind::value;
            if constexpr (Kind::value == IRTypeKind::INVALID)
                return;

            boost::mp11::mp_for_each<
                boost::describe::describe_enumerators<IRScalarType>>(
                [kind](auto scalarDesc)
                {
                    using Scalar = decltype(scalarDesc);
                    if (Scalar::value == IRScalarType::INVALID)
                        return;

                    // enum value
                    constexpr IRScalarType scalar = Scalar::value;

                    IRType type{
                        .kind = kind,
                        .elementType = scalar,
                        .rows = 4,
                        .columns = 4,
                    };
                    std::string typeString = type.ToString();
                    IRType parsedType = IRType::ParseType(typeString);
                    EXPECT_EQ(type, parsedType);
                    std::cerr << typeString << std::endl;
                });
        });
}
TEST(Parser, SimpleParse)
{
    const std::string code = R"(
     %frequency = OpParameter real "frequency";

     OpExport "audio" %frequency;

     )";

    Rainfall::RAIL::SyntaxParser parser;
    Rainfall::RAIL::SyntaxParser::ParseResult output = parser.Parse(code);
    EXPECT_TRUE(output.Success());
    EXPECT_EQ(output.instructions.size(), 2);
    EXPECT_EQ(output.instructions[0].opcode, "OpParameter");
    EXPECT_TRUE(output.instructions[0].result.has_value());
    EXPECT_EQ(output.instructions[0].result.value().name, "frequency");
    EXPECT_EQ(output.instructions[1].opcode, "OpExport");
    EXPECT_TRUE(boost::get<Rainfall::RAIL::AST::StringLiteral>(
        &output.instructions[1].operands[0]));
    EXPECT_EQ(boost::get<Rainfall::RAIL::AST::StringLiteral>(
                  &output.instructions[1].operands[0])
                  ->value,
              "audio");
    EXPECT_TRUE(boost::get<Rainfall::RAIL::AST::ValueRef>(
        &output.instructions[1].operands[1]));
    EXPECT_EQ(boost::get<Rainfall::RAIL::AST::ValueRef>(
                  &output.instructions[1].operands[1])
                  ->name,
              "frequency");
    /*      EXPECT_EQ(output.ops.size(), 2);
         EXPECT_TRUE(
             std::holds_alternative<Rainfall::RAIL::OpParameter>(output.ops[0]));
         EXPECT_TRUE(
             std::holds_alternative<Rainfall::RAIL::OpExport>(output.ops[1]));
         EXPECT_EQ(output.values.size(), 1);
         EXPECT_TRUE(output.values.find("frequency") != output.values.end()); */
}
TEST(Program, CompileSrc)
{
    const std::string code = R"(
     %frequency = OpParameter real "frequency";

     OpExport "audio" %frequency;

     )";

    Rainfall::RAIL::SyntaxParser parser;
    Rainfall::RAIL::SyntaxParser::ParseResult output = parser.Parse(code);
    Rainfall::RAIL::Program program;
    program.Build(output.instructions);
    std::vector<Rainfall::RAIL::Build::Built_Endpoint> endpoints =
        program.GetEndpoints();
    EXPECT_EQ(endpoints.size(), 1);
    EXPECT_EQ(endpoints[0].name, "audio");
    EXPECT_EQ(endpoints[0].type, Rainfall::RAIL::IRType::Scalar(
                                     Rainfall::RAIL::IRScalarType::real));
}
/*
TEST(CompilerTests, SimpleOscillator)
{

    const std::string code = R"(
    %frequency = OpParameter real "frequency";

    %sample    = OpSampleIndex u64;
    %sampleF   = OpConvert real %sample;
    %rate      = OpSampleRate real;

    %time      = OpDiv real %sampleF %rate;
    %phase     = OpPhase real %time %frequency;
    %signal    = OpSinNorm real %phase;

    OpExport "audio" %signal;

    )";

    Rainfall::RAIL::CompileOptions options{
        .backend = Rainfall::RAIL::Backend::LLVM,
        .optimization = Rainfall::RAIL::Optimization::None};
    Rainfall::RAIL::Module module{.source = code};
    Rainfall::RAIL::CompileResult result =
        Rainfall::RAIL::Compile(module, options);
    EXPECT_TRUE(result.success);
    EXPECT_EQ(result.errorCode, Rainfall::RAIL::CompileError::None);
} */