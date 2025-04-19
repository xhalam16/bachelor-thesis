#include "exceptions/core/GeneralError.hpp"

GeneralError::GeneralError(const std::string &message, ErrorCode error_code)
    : msg(message), code(error_code)
{
}

const char *GeneralError::what() const noexcept
{
    return msg.c_str();
}

ErrorCode GeneralError::get_code() const noexcept
{
    return code;
}
