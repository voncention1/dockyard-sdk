#ifndef _ZSTRINGVIEW_UTILS_DEFINED
#define _ZSTRINGVIEW_UTILS_DEFINED

#include <algorithm>
#include <compare>
#include <cstddef>
#include <functional>
#include <iterator>
#include <ostream>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>

#include <cdy/expected.hpp>

#include <format>
#include <version>

enum class zstring_error {
    empty,               // span has no room for the terminator
    not_null_terminated  // last element is not '\0'
};

namespace zstringview_detail {
    // Declared, never defined, not constexpr: reaching it during constant
    // evaluation is ill-formed, so a consteval ctor can "fail" at compile time.
    void zstring_view_literal_is_not_null_terminated();

    // Plain char pointers only (const char*, char*, const char* const&, ...).
    // Deliberately false for arrays (so they reach the array overloads),
    // nullptr_t, and anything that merely converts to a pointer.
    template <class P>
    concept c_string_pointer =
        std::is_pointer_v<std::remove_cvref_t<P>> &&
        std::is_convertible_v<P, const char*>;
}

class zstring_view {
public:
    using traits_type            = std::char_traits<char>;
    using value_type             = char;
    using pointer                = const char*;
    using const_pointer          = const char*;
    using reference              = const char&;
    using const_reference        = const char&;
    using const_iterator         = const char*;
    using iterator               = const_iterator;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    using reverse_iterator       = const_reverse_iterator;
    using size_type              = std::size_t;
    using difference_type        = std::ptrdiff_t;

    static constexpr size_type npos = std::string_view::npos;

private:
    std::span<const char> storage_;

    struct unchecked_t {};
    static constexpr char empty_storage_[1] = {'\0'};

    constexpr zstring_view(std::span<const char> s, unchecked_t) noexcept
        : storage_(s) {}

public:
        // ---- construction ----------------------------------------------------

    constexpr zstring_view() noexcept
        : storage_(empty_storage_, 1) {}

    constexpr zstring_view(const zstring_view&) noexcept            = default;
    constexpr zstring_view(zstring_view&&) noexcept                 = default;
    constexpr zstring_view& operator=(const zstring_view&) noexcept = default;
    constexpr zstring_view& operator=(zstring_view&&) noexcept      = default;

    // String literals / constexpr arrays: termination verified at compile time.
    template <std::size_t N>
    consteval zstring_view(const char (&str)[N]) noexcept
        : storage_(str, N) {
        static_assert(N > 0);
        if (str[N - 1] != '\0') {
            zstringview_detail::zstring_view_literal_is_not_null_terminated();
        }
    }

    // Mutable char buffers are runtime data: treat as a C string (same
    // precondition as the pointer constructor).
    template <std::size_t N>
    constexpr zstring_view(char (&str)[N]) noexcept
        : zstring_view(static_cast<const char*>(str)) {}

    // Runtime C strings. Precondition: non-null, null-terminated.
    // Constrained so arrays never land here and always take the overloads above.
    template <zstringview_detail::c_string_pointer P>
    constexpr zstring_view(P&& str) noexcept
        : storage_(static_cast<const char*>(str), traits_type::length(static_cast<const char*>(str)) + 1) {}

    zstring_view(std::nullptr_t) = delete;

    // std::string is guaranteed null-terminated.
    constexpr zstring_view(const std::string& s) noexcept
        : storage_(s.c_str(), s.size() + 1) {}

    // Explicit: a string_view carries no termination guarantee.
    // Precondition: sv.data()[sv.size()] == '\0' (a default-constructed view,
    // data() == nullptr, yields ""). Can't be checked here, since reading the
    // terminator may itself be out of bounds; use make(span) to validate.
    explicit constexpr zstring_view(std::string_view sv) noexcept
        : storage_(sv.data() != nullptr
                       ? std::span<const char>(sv.data(), sv.size() + 1)
                       : std::span<const char>(empty_storage_, 1)) {}

    // ---- assignment ------------------------------------------------------
    // Copy/move assignment are defaulted above. `z = "lit"` and `z = ptr` go
    // through the converting constructors, so literals are still checked at
    // compile time. Assigning a string_view is rejected; spell it out:
    //     z = zstring_view{sv};
    template <class T>
        requires std::is_same_v<T, std::string_view>
    zstring_view& operator=(T) = delete;

    // Validating factory for runtime data. Non-throwing, usable in constexpr.
    [[nodiscard]] static constexpr
    CDY::Expected<zstring_view, zstring_error>
    make(std::span<const char> s) noexcept {
        if (s.empty()) {
            return CDY::Unexpected{zstring_error::empty};
        }
        if (s.back() != '\0') {
            return CDY::Unexpected{zstring_error::not_null_terminated};
        }
        return zstring_view{s, unchecked_t{}};
    }

    // Unchecked escape hatches. Precondition: p[len] == '\0'.
    [[nodiscard]] static constexpr
    zstring_view from_raw_unchecked(const char* p, size_type len) noexcept {
        return zstring_view{std::span<const char>(p, len + 1), unchecked_t{}};
    }

    // Precondition: p points to a null-terminated string.
    [[nodiscard]] static constexpr
    zstring_view from_cstr_unchecked(const char* p) noexcept {
        return from_raw_unchecked(p, traits_type::length(p));
    }

    // ---- observers -------------------------------------------------------

    [[nodiscard]] constexpr const char* data()  const noexcept { return storage_.data(); }
    [[nodiscard]] constexpr const char* c_str() const noexcept { return storage_.data(); }
    [[nodiscard]] constexpr size_type size()    const noexcept { return storage_.size() - 1; }
    [[nodiscard]] constexpr size_type length()  const noexcept { return size(); }
    [[nodiscard]] constexpr size_type max_size() const noexcept { return npos - 1; }
    [[nodiscard]] constexpr bool empty()        const noexcept { return size() == 0; }

    [[nodiscard]] constexpr std::string_view view() const noexcept { return {data(), size()}; }
    constexpr operator std::string_view()           const noexcept { return view(); }

    // Includes the terminating '\0'.
    [[nodiscard]] constexpr std::span<const char> span() const noexcept { return storage_; }

    // ---- element access (no bounds checks; no throwing at()) -------------

    // Precondition: i <= size(). z[size()] is the terminator, which is valid.
    [[nodiscard]] constexpr const char& operator[](size_type i) const noexcept { return storage_[i]; }
    // Precondition: !empty().
    [[nodiscard]] constexpr const char& front() const noexcept { return storage_[0]; }
    [[nodiscard]] constexpr const char& back()  const noexcept { return storage_[size() - 1]; }

    // ---- iterators -------------------------------------------------------

    [[nodiscard]] constexpr const_iterator begin()  const noexcept { return data(); }
    [[nodiscard]] constexpr const_iterator end()    const noexcept { return data() + size(); }
    [[nodiscard]] constexpr const_iterator cbegin() const noexcept { return begin(); }
    [[nodiscard]] constexpr const_iterator cend()   const noexcept { return end(); }
    [[nodiscard]] constexpr const_reverse_iterator rbegin()  const noexcept { return const_reverse_iterator(end()); }
    [[nodiscard]] constexpr const_reverse_iterator rend()    const noexcept { return const_reverse_iterator(begin()); }
    [[nodiscard]] constexpr const_reverse_iterator crbegin() const noexcept { return rbegin(); }
    [[nodiscard]] constexpr const_reverse_iterator crend()   const noexcept { return rend(); }

    // ---- modifiers (only those that preserve termination) ----------------

    // n is clamped to size().
    constexpr void remove_prefix(size_type n) noexcept {
        storage_ = storage_.subspan(std::min(n, size()));
    }

    constexpr void swap(zstring_view& other) noexcept {
        std::swap(storage_, other.storage_);
    }

    // remove_suffix is intentionally absent: it would break termination.

    // ---- substrings ------------------------------------------------------

    // Tail substring stays terminated, so it stays a zstring_view.
    // pos is clamped to size().
    [[nodiscard]] constexpr zstring_view substr(size_type pos = 0) const noexcept {
        return zstring_view{storage_.subspan(std::min(pos, size())), unchecked_t{}};
    }

    // Arbitrary slice: not guaranteed terminated, so it's a string_view.
    // pos is clamped to size().
    [[nodiscard]] constexpr std::string_view substr(size_type pos, size_type n) const noexcept {
        return view().substr(std::min(pos, size()), n);
    }

    // ---- comparison / predicates -----------------------------------------

    [[nodiscard]] constexpr int compare(std::string_view s) const noexcept { return view().compare(s); }

    [[nodiscard]] constexpr bool starts_with(std::string_view s) const noexcept { return view().starts_with(s); }
    [[nodiscard]] constexpr bool starts_with(char c)             const noexcept { return view().starts_with(c); }
    [[nodiscard]] constexpr bool ends_with(std::string_view s)   const noexcept { return view().ends_with(s); }
    [[nodiscard]] constexpr bool ends_with(char c)               const noexcept { return view().ends_with(c); }
    [[nodiscard]] constexpr bool contains(std::string_view s)    const noexcept { return view().find(s) != npos; }
    [[nodiscard]] constexpr bool contains(char c)                const noexcept { return view().find(c) != npos; }

    // ---- searching -------------------------------------------------------

    [[nodiscard]] constexpr size_type find(std::string_view s, size_type pos = 0) const noexcept { return view().find(s, pos); }
    [[nodiscard]] constexpr size_type find(char c, size_type pos = 0)             const noexcept { return view().find(c, pos); }
    [[nodiscard]] constexpr size_type rfind(std::string_view s, size_type pos = npos) const noexcept { return view().rfind(s, pos); }
    [[nodiscard]] constexpr size_type rfind(char c, size_type pos = npos)             const noexcept { return view().rfind(c, pos); }

    [[nodiscard]] constexpr size_type find_first_of(std::string_view s, size_type pos = 0) const noexcept { return view().find_first_of(s, pos); }
    [[nodiscard]] constexpr size_type find_first_of(char c, size_type pos = 0)             const noexcept { return view().find_first_of(c, pos); }
    [[nodiscard]] constexpr size_type find_last_of(std::string_view s, size_type pos = npos) const noexcept { return view().find_last_of(s, pos); }
    [[nodiscard]] constexpr size_type find_last_of(char c, size_type pos = npos)             const noexcept { return view().find_last_of(c, pos); }

    [[nodiscard]] constexpr size_type find_first_not_of(std::string_view s, size_type pos = 0) const noexcept { return view().find_first_not_of(s, pos); }
    [[nodiscard]] constexpr size_type find_first_not_of(char c, size_type pos = 0)             const noexcept { return view().find_first_not_of(c, pos); }
    [[nodiscard]] constexpr size_type find_last_not_of(std::string_view s, size_type pos = npos) const noexcept { return view().find_last_not_of(s, pos); }
    [[nodiscard]] constexpr size_type find_last_not_of(char c, size_type pos = npos)             const noexcept { return view().find_last_not_of(c, pos); }

    // ---- non-member operators --------------------------------------------

    // One symmetric overload on string_view: covers zv==zv, zv=="lit",
    // zv==sv, sv==zv, zv==std::string without ambiguity (C++20 rewriting
    // supplies !=, <, >, <=, >= and reversed forms).
    friend constexpr bool operator==(std::string_view a, std::string_view b) noexcept {
        return a.compare(b) == 0;
    }
    friend constexpr std::strong_ordering operator<=>(std::string_view a, std::string_view b) noexcept {
        return a <=> b;
    }
    
    friend std::ostream& operator<<(std::ostream& os, zstring_view z) {
        return os << z.view();
    }
    friend constexpr void swap(zstring_view& a, zstring_view& b) noexcept { a.swap(b); }
};

// Ranges: cheap to copy, doesn't own its elements.
template <>
inline constexpr bool std::ranges::enable_borrowed_range<zstring_view> = true;
template <>
inline constexpr bool std::ranges::enable_view<zstring_view> = true;

// std::format support: reuse string_view's formatter so all the standard
// specs work ({:>10}, {:*^20}, {:.5}, {:s}, and {:?} in C++23).
template <>
struct std::formatter<zstring_view, char> : std::formatter<std::string_view, char> {
    template <class FormatContext>
    auto format(zstring_view z, FormatContext& ctx) const {
        return std::formatter<std::string_view, char>::format(z.view(), ctx);
    }
};

#if defined(__cpp_lib_format_ranges)
template <>
inline constexpr std::range_format std::format_kind<zstring_view> =
    std::range_format::disabled;
#endif

// Hash (not constexpr: std::hash<string_view> isn't).
template <>
struct std::hash<zstring_view> {
    [[nodiscard]] std::size_t operator()(zstring_view z) const noexcept {
        return std::hash<std::string_view>{}(z.view());
    }
};

inline namespace literals {
inline namespace zstring_view_literals {
    [[nodiscard]] consteval zstring_view operator""_zsv(const char* s, std::size_t n) noexcept {
        return zstring_view::from_raw_unchecked(s, n);
    }
}
}

template <std::size_t N>
constexpr auto join_zstr(std::initializer_list<zstring_view> parts) {
    std::array<char, N + 1> buf{}; // +1 for null terminator
    auto it = buf.begin();
    for (auto part : parts) {
        it = std::copy(part.begin(), part.end(), it);
    }
    *it = '\0';
    return buf;
}

template <std::size_t N>
constexpr zstring_view array_as_zsv(const std::array<char, N>& a) noexcept {
    return zstring_view{a.data()};
}

#endif /* _ZSTRINGVIEW_UTILS_DEFINED */