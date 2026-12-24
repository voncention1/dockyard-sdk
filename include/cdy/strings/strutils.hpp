#ifndef BYTE_HELPER_DEFINED
#define BYTE_HELPER_DEFINED
#include "zstring_view.hpp"

namespace CDY::strings {
    inline std::vector<std::byte> str_to_bytes(zstring_view str) {
        std::vector<std::byte> result;
        result.reserve(str.size());
    
        for (char ch : str) {
            result.push_back(
                static_cast<std::byte>(static_cast<unsigned char>(ch))
            );
        }
        return result;
    }

    inline std::string extract_str_between(
        const std::string& path,
        const std::string& identifier,
        const std::string& compare_target
    ) {
        size_t start = path.find(identifier);
    
        if (start == std::string::npos)
            return "";
    
        start += identifier.length();
    
        // Skip the separator after identifier
        if (start < path.length() && path[start] == '/')
            start++;
    
        size_t end = path.find("/" + compare_target, start);
    
        if (end == std::string::npos)
            return "";
    
        return path.substr(start, end - start);
    }
}
#endif /* BYTE_HELPER_DEFINED */