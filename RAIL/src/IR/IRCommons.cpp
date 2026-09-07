#include "IR/IRCommons.hpp"
bool Rainfall::RAIL::IRType::IsValidType(const std::string &name)
{
    try
    {
        IRType type = IRType::ParseType(name);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

std::string Rainfall::RAIL::IRType::ToString() const
{
    if (kind == IRTypeKind::INVALID || elementType == IRScalarType::INVALID)
    {
        throw std::runtime_error(
            "Invalid IRType: kind=" + std::to_string(static_cast<int>(kind)) +
            ", elementType=" + std::to_string(static_cast<int>(elementType)));
    }
    switch (kind)
    {
    case IRTypeKind::scalar:
        return std::string("scalar<") +
               boost::describe::enum_to_string(elementType, "INVALID") + ">";
    case IRTypeKind::complex:
        return std::string("complex<") +
               boost::describe::enum_to_string(elementType, "INVALID") + ">";
    case IRTypeKind::vector:
        return std::string("vector<") + std::to_string(rows) + "," +
               boost::describe::enum_to_string(elementType, "INVALID") + ">";
    case IRTypeKind::matrix:
        return std::string("matrix<") + std::to_string(rows) + "," +
               std::to_string(columns) + "," +
               boost::describe::enum_to_string(elementType, "INVALID") + ">";
    default:
        throw std::runtime_error("Unsupported IRTypeKind: " +
                                 std::to_string(static_cast<int>(kind)));
    }
}
Rainfall::RAIL::IRType
Rainfall::RAIL::IRType::ParseType(std::string_view typeString)
{
    /*
    Scalar<IRScalarType>
    Complex<IRScalarType>
    Vector<N, IRScalarType>
    Matrix<R, C, IRScalarType>
    */
    std::string lowerTypeString = std::string(typeString);
    std::transform(lowerTypeString.begin(), lowerTypeString.end(),
                   lowerTypeString.begin(), ::tolower);

    if (lowerTypeString.find_first_of('<') == std::string::npos)
    {
        IRScalarType elementType;
        bool elementTypeSuccess =
            boost::describe::enum_from_string(lowerTypeString, elementType);
        if (!elementTypeSuccess)
        {
            throw std::runtime_error(
                "Failed to parse IRScalarType from string: " +
                std::string(lowerTypeString));
        }
        return IRType{IRTypeKind::scalar, elementType};
    }

    {
        IRTypeKind kind;
        const std::string_view stringBeforeKind =
            lowerTypeString.substr(0, lowerTypeString.find('<'));
        const std::string_view stringWithinKind = lowerTypeString.substr(
            lowerTypeString.find('<') + 1,
            lowerTypeString.find('>') - lowerTypeString.find('<') - 1);
        bool kindSuccess =
            boost::describe::enum_from_string(stringBeforeKind, kind);
        if (!kindSuccess)
        {
            throw std::runtime_error(
                "Failed to parse IRTypeKind from string: " +
                std::string(stringBeforeKind));
        }
        if (kind == IRTypeKind::scalar || kind == IRTypeKind::complex)
        {
            IRScalarType elementType;
            bool elementTypeSuccess = boost::describe::enum_from_string(
                stringWithinKind, elementType);
            if (!elementTypeSuccess)
            {
                throw std::runtime_error(
                    "Failed to parse IRScalarType from string: " +
                    std::string(stringWithinKind));
            }
            return IRType{kind, elementType};
        }
        else if (kind == IRTypeKind::vector)
        {
            const auto commaPos = stringWithinKind.find(',');
            if (commaPos == std::string_view::npos)
            {
                throw std::runtime_error("Failed to parse Vector type: " +
                                         std::string(stringWithinKind));
            }
            uint32_t size =
                std::stoul(std::string(stringWithinKind.substr(0, commaPos)));
            IRScalarType elementType;
            bool elementTypeSuccess = boost::describe::enum_from_string(
                stringWithinKind.substr(commaPos + 1), elementType);
            if (!elementTypeSuccess)
            {
                throw std::runtime_error(
                    "Failed to parse IRScalarType from string: " +
                    std::string(stringWithinKind.substr(commaPos + 1)));
            }
            return IRType{kind, elementType, size};
        }
        else if (kind == IRTypeKind::matrix)
        {
            const auto firstCommaPos = stringWithinKind.find(',');
            const auto secondCommaPos =
                stringWithinKind.find(',', firstCommaPos + 1);
            if (firstCommaPos == std::string_view::npos ||
                secondCommaPos == std::string_view::npos)
            {
                throw std::runtime_error("Failed to parse Matrix type: " +
                                         std::string(stringWithinKind));
            }
            uint32_t rows = std::stoul(
                std::string(stringWithinKind.substr(0, firstCommaPos)));
            uint32_t columns = std::stoul(std::string(stringWithinKind.substr(
                firstCommaPos + 1, secondCommaPos - firstCommaPos - 1)));
            IRScalarType elementType;
            bool elementTypeSuccess = boost::describe::enum_from_string(
                stringWithinKind.substr(secondCommaPos + 1), elementType);
            if (!elementTypeSuccess)
            {
                throw std::runtime_error(
                    "Failed to parse IRScalarType from string: " +
                    std::string(stringWithinKind.substr(secondCommaPos + 1)));
            }
            return IRType{kind, elementType, rows, columns};
        }
        throw std::runtime_error("Unsupported IRTypeKind: " +
                                 std::string(stringWithinKind));
    }
}
bool Rainfall::RAIL::IRType::operator==(const IRType &o) const
{
    bool rowEqual = (rows == o.rows);
    bool columnEqual = (columns == o.columns);
    bool kindEqual = (kind == o.kind);
    bool elementTypeEqual = (elementType == o.elementType);
    bool result = kindEqual && elementTypeEqual;
    switch (kind)
    {
    case IRTypeKind::vector:
        result = result && rowEqual;
        break;
    case IRTypeKind::matrix:
        result = result && rowEqual && columnEqual;
        break;
    default:
        break;
    }
    return result;
}
bool Rainfall::RAIL::IRTypeConstraint::Matches(const IRType &type) const
{
    if (!MatchesKind(type.kind))
        return false;

    if (!MatchesElementType(type.elementType))
        return false;

    return true;
}
bool Rainfall::RAIL::IRTypeConstraint::MatchesKind(IRTypeKind kind) const
{
    IRTypeKindFlags flag;

    switch (kind)
    {
    case IRTypeKind::scalar:
        flag = IRTypeKindFlags::Scalar;
        break;

    case IRTypeKind::vector:
        flag = IRTypeKindFlags::Vector;
        break;

    case IRTypeKind::matrix:
        flag = IRTypeKindFlags::Matrix;
        break;

    default:
        return false;
    }

    return (std::to_underlying(kinds) & std::to_underlying(flag)) != 0;
}
bool Rainfall::RAIL::IRTypeConstraint::MatchesElementType(
    IRScalarType type) const
{
    IRScalarTypeFlags flag;

    switch (type)
    {
    case IRScalarType::f32:
        flag = IRScalarTypeFlags::F32;
        break;

    case IRScalarType::f64:
        flag = IRScalarTypeFlags::F64;
        break;

    case IRScalarType::real:
        flag = IRScalarTypeFlags::Real;
        break;

    // ...
    default:
        return false;
    }

    return (std::to_underlying(elementTypes) & std::to_underlying(flag)) != 0;
}
