#ifndef ERROR_MAMAGMENT_HPP
#define ERROR_MAMAGMENT_HPP

#include <exception>
#include <iostream>

namespace ErrorManager
{
    inline void throw_error (const std::string& context, const std::string& message)
    {
        throw std::runtime_error(context + " : " + message);
    }

    inline void warning_error(const std::string& context, const std::string& message)
    {
        std::cerr << "[Warning] " << context << " : " << message << std::endl;
    }
}

#endif