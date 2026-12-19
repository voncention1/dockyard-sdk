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
}
#endif /* BYTE_HELPER_DEFINED */