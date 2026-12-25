#ifndef BYTE_HELPER_DEFINED
#define BYTE_HELPER_DEFINED
#include "zstring_view.hpp"
#include <utility>
#include <cctype>
#include <algorithm>

namespace CDY::strings {
    namespace detail {
        struct parsed_header {
            std::string key;
            std::string value;
            zstring_view remaining;
            std::size_t consumed{0};
        };
    }

    inline std::vector<std::byte> str_to_bytes(zstring_view str) noexcept {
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
    ) noexcept {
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

    inline std::optional<detail::parsed_header> extract_header(zstring_view original) noexcept{
        zstring_view::size_type key_pos = original.find(':');
        zstring_view::size_type value_pos = original.find("\r\n");
        if(
            key_pos == zstring_view::npos ||
            value_pos == zstring_view::npos ||
            key_pos > value_pos) {
            return std::nullopt;
        }
        // Skip leading whitespace (space or tab)
        auto value_start = key_pos + 1;
        while (value_start < value_pos && (original[value_start] == ' ' || original[value_start] == '\t')) {
            ++value_start;
        }
        auto value_end = value_pos;
        while (value_end > value_start && (original[value_end - 1] == ' ' || original[value_end - 1] == '\t')) {
            --value_end;
        }

        std::string key = std::string(original.substr(0, key_pos));
        std::string value(original.substr(value_start, value_end - value_start));

        return detail::parsed_header{
            .key = std::move(key),
            .value = std::move(value),
            .remaining = original,
            .consumed = value_pos + 2
        };
    }
    inline std::optional<detail::parsed_header> extract_header(const detail::parsed_header &header) noexcept {
        zstring_view::size_type key_pos = header.remaining.find(':', header.consumed);
        zstring_view::size_type value_pos = header.remaining.find("\r\n", header.consumed);
        if(
            key_pos == zstring_view::npos ||
            value_pos == zstring_view::npos ||
            key_pos > value_pos) {
            return std::nullopt;
        }
        // Delete trailing whitespaces
        auto value_start = key_pos + 1;
        while (value_start < value_pos && (header.remaining[value_start] == ' ' || header.remaining[value_start] == '\t')) {
            ++value_start;
        }
        auto value_end = value_pos;
        while (value_end > value_start && (header.remaining[value_end - 1] == ' ' || header.remaining[value_end - 1] == '\t')) {
            --value_end;
        }
        std::string key = std::string(header.remaining.substr(header.consumed, key_pos - header.consumed));
        std::string value(header.remaining.substr(value_start, value_end - value_start));

        return detail::parsed_header{
            .key = std::move(key),
            .value = std::move(value),
            .remaining = header.remaining,
            .consumed = value_pos + 2
        };
    }
    inline bool iequals(std::string_view a, std::string_view b) noexcept {
        return std::ranges::equal(a, b, [](unsigned char x, unsigned char y) {
            return std::tolower(x) == std::tolower(y);
        });
    }
}
#endif /* BYTE_HELPER_DEFINED */