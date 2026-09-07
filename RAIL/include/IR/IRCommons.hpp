#pragma once

#include <algorithm>
#include <boost/describe.hpp>
#include <boost/describe/enum_from_string.hpp>
#include <boost/describe/enum_to_string.hpp>
#include <boost/uuid/uuid.hpp>
#include <complex>
#include <utility>
#include <variant>
namespace Rainfall::RAIL
{
enum class IRScalarType
{
    INVALID = 0,
    real, // platform defined

    // i16,
    i32,
    i64,

    // f16,
    f32,
    f64,

    /*     // Fixed point float
        ff16,
        ff32,
        ff64, */

    boolean,
};
BOOST_DESCRIBE_ENUM(IRScalarType, real, i32, i64, f32, f64, boolean)
enum class IRTypeKind
{
    INVALID = 0,
    scalar,
    complex,
    vector,
    matrix
};
BOOST_DESCRIBE_ENUM(IRTypeKind, INVALID, scalar, complex, vector, matrix)
enum class IRTypeKindFlags : uint32_t
{
    None = 0,
    Scalar = 1 << 0,
    Complex = 1 << 1,
    Vector = 1 << 2,
    Matrix = 1 << 3,

    Any = Scalar | Complex | Vector | Matrix
};
BOOST_DESCRIBE_ENUM(IRTypeKindFlags, None, Scalar, Complex, Vector, Matrix, Any)

enum class IRScalarTypeFlags : uint32_t
{
    None = 0,

    Bool = 1 << 0,

    I32 = 1 << 1,
    U32 = 1 << 2,
    I64 = 1 << 3,
    U64 = 1 << 4,

    F32 = 1 << 5,
    F64 = 1 << 6,

    Real = 1 << 7,

    AnyInteger = I32 | U32 | I64 | U64,

    AnyFloatingPoint = F32 | F64 | Real,

    AnyNumeric = AnyInteger | AnyFloatingPoint
};
BOOST_DESCRIBE_ENUM(IRScalarTypeFlags, None, Bool, I32, U32, I64, U64, F32, F64,
                    Real, AnyInteger, AnyFloatingPoint, AnyNumeric)

constexpr IRScalarTypeFlags operator|(IRScalarTypeFlags a, IRScalarTypeFlags b)
{
    return static_cast<IRScalarTypeFlags>(std::to_underlying(a) |
                                          std::to_underlying(b));
}

constexpr bool HasFlag(IRScalarTypeFlags value, IRScalarTypeFlags flag)
{
    return (std::to_underlying(value) & std::to_underlying(flag)) != 0;
}
using ValueID = boost::uuids::uuid;

struct OpConstructContext
{
    size_t instructionIndex;
    size_t lineIndex;
};
struct IRType
{
    IRTypeKind kind = IRTypeKind::INVALID;
    IRScalarType elementType = IRScalarType::INVALID;

    // Used by vectors/matrices.
    uint32_t rows = 1;
    uint32_t columns = 1;

    static IRType Scalar(IRScalarType elementType)
    {
        return IRType{
            .kind = IRTypeKind::scalar,
            .elementType = elementType,
            .rows = 1,
            .columns = 1,
        };
    }
    static IRType Complex(IRScalarType elementType)
    {
        return IRType{
            .kind = IRTypeKind::complex,
            .elementType = elementType,
            .rows = 1,
            .columns = 1,
        };
    }
    static IRType Vector(IRScalarType elementType, uint32_t rows)
    {
        return IRType{
            .kind = IRTypeKind::vector,
            .elementType = elementType,
            .rows = rows,
            .columns = 1,
        };
    }

    static IRType Matrix(IRScalarType elementType, uint32_t rows, uint32_t columns)
    {
        return IRType{
            .kind = IRTypeKind::matrix,
            .elementType = elementType,
            .rows = rows,
            .columns = columns,
        };
    }
    bool operator==(const IRType &o) const;

    static bool IsValidType(const std::string &name);
    std::string ToString() const;
    static IRType ParseType(std::string_view typeString);
};
struct IRTypeConstraint
{
    IRTypeKindFlags kinds = IRTypeKindFlags::Any;
    IRScalarTypeFlags elementTypes = IRScalarTypeFlags::AnyNumeric;

    bool Matches(const IRType &type) const;

  private:
    bool MatchesKind(IRTypeKind kind) const;

    bool MatchesElementType(IRScalarType type) const;
};
using EndpointID = boost::uuids::uuid;


} // namespace Rainfall::RAIL