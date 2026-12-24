#   ifndef CDY_JSON_DEFINED
#   define CDY_JSON_DEFINED

#include <yyjson.h>
#include <string_view>
#include <optional>
#include <concepts>
#include <type_traits>
#include <memory>
#include <variant>
#include <cstddef>
#include <cdy/expected.hpp>
#include <string>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <initializer_list>
#include <iterator>
#include <limits>
#include <ranges>
#include <tuple>
#include <utility>

#include <cdy/strings/zstring_view.hpp>

namespace CDY::utils {
    template <typename T>
    concept JsonExtractable = 
        std::same_as<std::decay_t<T>, bool> ||
        (std::integral<std::decay_t<T>> && !std::same_as<std::decay_t<T>, bool>) ||
        std::floating_point<std::decay_t<T>> ||
        (std::convertible_to<T, std::string_view> && !std::same_as<std::decay_t<T>, std::nullptr_t>) ||
        (std::convertible_to<T, zstring_view> && !std::same_as<std::decay_t<T>, std::nullptr_t>);

    using json_read_flag = yyjson_read_flag;
    using json_write_flag = yyjson_write_flag;

    struct json_read_error {
        yyjson_read_code code;
        const char* msg;
        size_t pos;
    };

    using json_write_error = yyjson_write_err;

    // ######## SCHEMA / REFLECTION (C++20, ADL-based) ########
    //
    // A type opts in with a free function found through ADL:
    //
    //   constexpr auto _CDY_to_json_schema(CDY::utils::json_tag<Player>) noexcept {
    //       using namespace CDY::utils;
    //       return json_schema{ json_field("name", &Player::name),
    //                           json_field("hp",   &Player::hp).optional() };
    //   }
    //
    // or with the macros at the bottom of this file (CDY_JSON_SCHEMA / CDY_JSON_SCHEMA_FRIEND).
    // Then: json_dump(v), json_load<T>(text), value.load<T>(), writer["k"] = v, ...

    struct json_load_error {
        enum class code_t : std::uint8_t { parse_error, type_mismatch, missing_field, out_of_range, size_mismatch };

        code_t      code{code_t::type_mismatch};
        std::string path;           // "$.items[2].hp"
        const char* detail{""};     // static string
        std::size_t pos{0};         // byte offset, parse_error only

        [[nodiscard]] std::string message() const {
            if (code == code_t::parse_error)
                return std::string{"parse error at byte "} + std::to_string(pos) + ": " + detail;
            return path + ": " + detail;
        }
    };

    // Argument of the ADL hook. Its template argument makes T's namespace (and T's hidden
    // friends) associated, so the hook is found without needing an object.
    template <typename T>
    struct json_tag { using type = T; };

    template <typename C, typename M>
    struct json_field_desc {
        std::string_view name;      // always a string literal -> static storage
        M C::*           ptr;
        bool             is_optional = false;

        // Missing key is OK: the member keeps its default-initialised value on load.
        // (std::optional<> members are implicitly optional.)
        [[nodiscard]] constexpr json_field_desc optional() const noexcept {
            auto c = *this;
            c.is_optional = true;
            return c;
        }
    };

    // Literal-only name: the writer borrows it without copying, so it must outlive any doc.
    template <std::size_t N, typename C, typename M>
        requires std::is_object_v<M>
    [[nodiscard]] constexpr json_field_desc<C, M> json_field(const char (&name)[N], M C::* ptr) noexcept {
        return { std::string_view{name}, ptr, false };
    }

    template <typename... Fs>
    struct json_schema {
        std::tuple<Fs...> fields;
        constexpr explicit json_schema(Fs... fs) noexcept : fields{fs...} {}
    };
    template <typename... Fs> json_schema(Fs...) -> json_schema<Fs...>;

    template <typename... Fs>
    [[nodiscard]] constexpr bool json_schema_names_unique(const json_schema<Fs...>& s) noexcept {
        const auto names = std::apply(
            [](const auto&... f) { return std::array<std::string_view, sizeof...(Fs)>{ f.name... }; },
            s.fields);
        for (std::size_t i = 0; i < names.size(); ++i)
            for (std::size_t j = i + 1; j < names.size(); ++j)
                if (names[i] == names[j]) return false;
        return true;
    }

    template <typename T>
    concept JsonReflectable = requires { _CDY_to_json_schema(json_tag<T>{}); };

    namespace detail {
        template <typename T>
        constexpr auto json_make_schema() noexcept {
            // Fails to compile if the hook is not constexpr: that is intended.
            constexpr auto s = _CDY_to_json_schema(json_tag<T>{});
            static_assert(json_schema_names_unique(s), "CDY json: duplicate field name in schema");
            return s;
        }
    }

    // The validated, constexpr schema of T.
    template <typename T>
    inline constexpr auto json_schema_v = detail::json_make_schema<T>();

    // Visit every reflected member: fn(const json_field_desc&, member_ref)
    template <typename T, typename F>
        requires JsonReflectable<std::remove_cv_t<T>>
    constexpr void json_for_each_field(T& obj, F&& fn) {
        std::apply([&](const auto&... f) { (fn(f, obj.*(f.ptr)), ...); },
                   json_schema_v<std::remove_cv_t<T>>.fields);
    }

    namespace detail {
        template <typename T> inline constexpr bool json_always_false = false;

        template <typename T> struct is_optional : std::false_type {};
        template <typename U> struct is_optional<std::optional<U>> : std::true_type {};

        template <typename T> struct is_std_array : std::false_type {};
        template <typename U, std::size_t N> struct is_std_array<std::array<U, N>> : std::true_type {};

        template <typename T>
        concept JsonStringLike = std::convertible_to<const T&, std::string_view>;

        template <typename T>
        concept JsonMapLike = requires { typename T::key_type; typename T::mapped_type; };

        enum class json_int_result : std::uint8_t { ok, not_integer, out_of_range };

        // yyjson parses non-negative integers as UINT and negatives as SINT, so both must be
        // handled. Range-checked: never wraps or truncates.
        template <std::integral U>
            requires (!std::same_as<U, bool>)
        [[nodiscard]] json_int_result json_read_integer(yyjson_val* r, U& out) noexcept {
            const auto store_unsigned = [&](std::uint64_t x) noexcept {
                if (x > static_cast<std::uint64_t>(std::numeric_limits<U>::max())) return json_int_result::out_of_range;
                out = static_cast<U>(x);
                return json_int_result::ok;
            };
            if (yyjson_is_uint(r)) return store_unsigned(yyjson_get_uint(r));
            if (yyjson_is_sint(r)) {
                const std::int64_t s = yyjson_get_sint(r);
                if (s >= 0) return store_unsigned(static_cast<std::uint64_t>(s));
                if constexpr (std::is_signed_v<U>) {
                    if (s < static_cast<std::int64_t>(std::numeric_limits<U>::min())) return json_int_result::out_of_range;
                    out = static_cast<U>(s);
                    return json_int_result::ok;
                } else {
                    return json_int_result::out_of_range;
                }
            }
            return json_int_result::not_integer;
        }
    }

    // Anything the schema layer can write: reflectable structs, maps, ranges, optionals.
    // (Scalars/strings keep going through the existing JsonExtractable overloads.)
    template <typename T>
    concept JsonMappable = !JsonExtractable<T> && (
        JsonReflectable<T> ||
        detail::JsonMapLike<T> ||
        detail::is_optional<T>::value ||
        (std::ranges::input_range<const T> && !detail::JsonStringLike<T>));

    // Custom deleter for unique_ptr wrapper
    struct json_context_deleter {
        void operator()(yyjson_doc* doc) const noexcept;
    };

    using json_doc = std::unique_ptr<yyjson_doc, json_context_deleter>;

    class json_array;
    class json_object;

    class json_value {
        yyjson_val* val_{nullptr};

    public:
        enum class type : uint8_t {
            Null = YYJSON_TYPE_NULL,
            Boolean = YYJSON_TYPE_BOOL,
            Number = YYJSON_TYPE_NUM,
            String = YYJSON_TYPE_STR,
            Array = YYJSON_TYPE_ARR,
            Object = YYJSON_TYPE_OBJ,
            None = YYJSON_TYPE_NONE
        };

        // Fast type query
        [[nodiscard]] inline type get_type() const noexcept {
            if (!val_) return type::Null;
            return static_cast<type>(yyjson_get_type(val_));
        }
        // Forward declarations for nested traversal types
        struct element;
        class array_iterator;
        struct array_range;
        class object_iterator;
        struct object_range;

        constexpr json_value() noexcept = default;
        constexpr json_value(yyjson_val* val) noexcept : val_(val) {}

        explicit operator bool() const noexcept { return val_ != nullptr; }
        [[nodiscard]] yyjson_val* raw() const noexcept { return val_; }

        // Lookups
        [[nodiscard]] json_value operator[](std::string_view key) const noexcept;
        [[nodiscard]] json_value operator[](size_t index) const noexcept;

        [[nodiscard]] bool is_array()  const noexcept { return val_ && yyjson_is_arr(val_); }
        [[nodiscard]] bool is_object() const noexcept { return val_ && yyjson_is_obj(val_); }

        // Borrowed typed views. Falsy if the value isn't that type.
        [[nodiscard]] json_array  as_array()  const noexcept;
        [[nodiscard]] json_object as_object() const noexcept;

        // Traversal ranges
        [[nodiscard]] json_array  array()  const noexcept;
        [[nodiscard]] json_object object() const noexcept;

        // Type extractors helper, prefer to use `as_or`
        template <JsonExtractable T>
        [[nodiscard]] std::optional<T> as() const noexcept {
            if (!val_) return std::nullopt;

            if constexpr (std::same_as<T, bool>) {
                if (yyjson_is_bool(val_)) return yyjson_get_bool(val_);
            } else if constexpr (std::integral<T>) {
                // yyjson stores non-negative ints as UINT and negatives as SINT: accept both, range-checked.
                T out{};
                if (detail::json_read_integer(val_, out) == detail::json_int_result::ok) return out;
            } else if constexpr (std::floating_point<T>) {
                if (yyjson_is_real(val_)) return static_cast<T>(yyjson_get_real(val_));
                if (yyjson_is_num(val_)) return static_cast<T>(yyjson_get_num(val_));
            } else if constexpr (std::same_as<T, std::string_view>) {
                if (yyjson_is_str(val_)) {
                    return std::string_view{yyjson_get_str(val_), yyjson_get_len(val_)};
                }
            } else if constexpr (std::same_as<T, zstring_view>) {
                if (yyjson_is_str(val_)) {
                    return zstring_view{yyjson_get_str(val_)};
                }
            }
            return std::nullopt;
        }

        // Non-owning view of the JSON
        template <JsonExtractable T>
        [[nodiscard]] auto as_or(T&& default_value) const noexcept {
            using DecayedT = std::decay_t<T>;

            // Handle string literal / const char* transparently as zstring_view
            if constexpr (std::same_as<DecayedT, const char*>) {
                return as<zstring_view>().value_or(zstring_view{default_value});
            } else {
                return as<DecayedT>().value_or(std::forward<T>(default_value));
            }
        }

        template <JsonExtractable T>
        [[nodiscard]] std::optional<T> to() const noexcept {
            if constexpr (std::same_as<T, std::string>) {
                if (auto sv = as<std::string_view>()) {
                    return std::string{*sv}; // Deep copy into owned std::string
                }
                return std::nullopt;
            } else {
                return as<T>();
            }
        }

        // Returns an owned copy safely
        template <JsonExtractable T>
        [[nodiscard]] T get_or(T&& default_value) const noexcept {
            using ValueType = std::decay_t<T>;

            if constexpr (std::same_as<ValueType, std::string> || std::same_as<ValueType, const char*>) {
                if (auto sv = as<std::string_view>()) {
                    return std::string{*sv};
                }
                return std::string(std::forward<T>(default_value));
            } else {
                return to<ValueType>().value_or(std::forward<T>(default_value));
            }
        }

        // Schema-driven mapping: reflectable structs (ADL `_CDY_to_json_schema`), containers, optionals, scalars.
        template <typename T>
        [[nodiscard]] Expected<T, json_load_error> load() const;

        [[nodiscard]] Expected<std::string, json_write_error> to_string(json_write_flag flag = YYJSON_WRITE_NOFLAG) const;
    };

    class json_array {
        yyjson_val* arr_{nullptr};
    public:
        using iterator   = json_value::array_iterator;
        using value_type = json_value;

        json_array() noexcept = default;
        explicit json_array(yyjson_val* v) noexcept
            : arr_(v && yyjson_is_arr(v) ? v : nullptr) {}

        explicit operator bool() const noexcept { return arr_ != nullptr; }
        [[nodiscard]] yyjson_val* raw()   const noexcept { return arr_; }
        [[nodiscard]] json_value  value() const noexcept { return json_value{arr_}; }

        [[nodiscard]] size_t size()  const noexcept { return yyjson_arr_size(arr_); }  // 0 for null
        [[nodiscard]] bool   empty() const noexcept { return size() == 0; }

        // O(1) for flat arrays, linear otherwise (yyjson limitation)
        [[nodiscard]] json_value operator[](size_t i) const noexcept { return json_value{yyjson_arr_get(arr_, i)}; }
        [[nodiscard]] json_value front() const noexcept { return json_value{yyjson_arr_get_first(arr_)}; }
        [[nodiscard]] json_value back()  const noexcept { return json_value{yyjson_arr_get_last(arr_)}; }

        [[nodiscard]] iterator begin() const noexcept;
        [[nodiscard]] iterator end()   const noexcept;
    };

    class json_object {
        yyjson_val* obj_{nullptr};
    public:
        using iterator   = json_value::object_iterator;
        using value_type = json_value::element;

        json_object() noexcept = default;
        explicit json_object(yyjson_val* v) noexcept
            : obj_(v && yyjson_is_obj(v) ? v : nullptr) {}

        explicit operator bool() const noexcept { return obj_ != nullptr; }
        [[nodiscard]] yyjson_val* raw()   const noexcept { return obj_; }
        [[nodiscard]] json_value  value() const noexcept { return json_value{obj_}; }

        [[nodiscard]] size_t size()  const noexcept { return yyjson_obj_size(obj_); }
        [[nodiscard]] bool   empty() const noexcept { return size() == 0; }

        // Linear key scan (yyjson objects have no hash index)
        [[nodiscard]] json_value operator[](std::string_view key) const noexcept {
            return json_value{yyjson_obj_getn(obj_, key.data(), key.size())};
        }
        [[nodiscard]] bool contains(std::string_view key) const noexcept {
            return yyjson_obj_getn(obj_, key.data(), key.size()) != nullptr;
        }

        [[nodiscard]] iterator begin() const noexcept;
        [[nodiscard]] iterator end()   const noexcept;
    };

    // Nested Iterator & Range Declarations
    struct json_value::element {
        std::string_view key;
        json_value value;
    };

    class json_value::array_iterator {
        yyjson_arr_iter iter_{};
        json_value current_{nullptr};

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type        = json_value;
        using difference_type   = std::ptrdiff_t;
        using pointer           = const json_value*;
        using reference         = const json_value&;

        array_iterator() noexcept = default;
        explicit array_iterator(yyjson_val* arr) noexcept;

        reference operator*() const noexcept { return current_; }
        pointer operator->() const noexcept { return &current_; }

        array_iterator& operator++() noexcept;
        bool operator==(const array_iterator& other) const noexcept;
        bool operator!=(const array_iterator& other) const noexcept;
    };

    struct json_value::array_range {
        yyjson_val* arr_{nullptr};
        [[nodiscard]] array_iterator begin() const noexcept;
        [[nodiscard]] array_iterator end() const noexcept;
    };

    class json_value::object_iterator {
        yyjson_obj_iter iter_{};
        element current_{{}, json_value{nullptr}};

        void fetch_next() noexcept;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type        = element;
        using difference_type   = std::ptrdiff_t;
        using pointer           = const element*;
        using reference         = const element&;

        object_iterator() noexcept = default;
        explicit object_iterator(yyjson_val* obj) noexcept;

        reference operator*() const noexcept { return current_; }
        pointer operator->() const noexcept { return &current_; }

        object_iterator& operator++() noexcept;
        bool operator==(const object_iterator& other) const noexcept;
        bool operator!=(const object_iterator& other) const noexcept;
    };

    struct json_value::object_range {
        yyjson_val* obj_{nullptr};
        [[nodiscard]] object_iterator begin() const noexcept;
        [[nodiscard]] object_iterator end() const noexcept;
    };


    // ###### JSON_DOCUMENT ######

    class json_document {
        json_doc document{};

        explicit json_document(json_doc doc) noexcept : document(std::move(doc)) {}

    public:
        json_document() noexcept = default;

        
        json_document(json_document&&) noexcept = default;
        json_document& operator=(json_document&&) noexcept = default;
        
        json_document(const json_document&) = delete;
        json_document& operator=(const json_document&) = delete;

        static Expected<json_document, json_read_error> from_file(std::string_view path, json_read_flag flag = YYJSON_READ_ALLOW_COMMENTS | YYJSON_READ_ALLOW_TRAILING_COMMAS) noexcept;
        static Expected<json_document, json_read_error> from_string(std::string_view json_data, json_read_flag flag = YYJSON_READ_ALLOW_COMMENTS | YYJSON_READ_ALLOW_TRAILING_COMMAS) noexcept;

        [[nodiscard]] json_value root() const noexcept;

        // Key / Index forwarding
        [[nodiscard]] json_value operator[](std::string_view key) const noexcept;
        [[nodiscard]] json_value operator[](size_t index) const noexcept;

        // Traversal forwarding
        [[nodiscard]] json_array array() const noexcept;
        [[nodiscard]] json_object object() const noexcept;


        // Schema-driven mapping of the root value, see json_value::load.
        template <typename T>
        [[nodiscard]] Expected<T, json_load_error> load() const;

        [[nodiscard]] Expected<std::string, json_write_error> to_string(json_write_flag flag = YYJSON_WRITE_NOFLAG) const;
        std::optional<json_write_error> save_to_file(std::string_view path, json_write_flag flag = YYJSON_WRITE_PRETTY) const noexcept;

        [[nodiscard]] inline yyjson_doc *raw() const noexcept { return document.get(); }
    };

    // ######## JSON WRITERS ########

    struct json_value_builder;

    using json_pair = std::pair<std::string_view, json_value_builder>;

    // Variant representation for dynamic nested structures
    struct json_value_builder {
        using object_type = std::initializer_list<json_pair>;
        using array_type  = std::initializer_list<json_value_builder>;

        std::variant<
            std::nullptr_t,
            bool,
            int64_t,
            uint64_t,
            double,
            std::string_view,
            object_type,
            array_type
        > value;

        // --- Basic Value Constructors ---
        json_value_builder(std::nullptr_t) : value(nullptr) {}
        json_value_builder(bool v) : value(v) {}
        json_value_builder(int v) : value(static_cast<int64_t>(v)) {}
        json_value_builder(int64_t v) : value(v) {}
        json_value_builder(uint64_t v) : value(v) {}
        json_value_builder(double v) : value(v) {}
        template <std::size_t N>
        json_value_builder(const char (&v)[N]) : value(std::string_view{v, N - 1}) {}
        json_value_builder(const char* v) : value(std::string_view(v ? v : "")) {}
        json_value_builder(std::string_view v) : value(v) {}
        json_value_builder(const std::string& v) : value(std::string_view(v)) {}

        // --- Containers ---
        json_value_builder(object_type obj) : value(obj) {}
        json_value_builder(array_type arr)  : value(arr) {}
    };

    struct json_mut_context_deleter {
        void operator()(yyjson_mut_doc* doc) const noexcept;
    };

    using json_mut_doc = std::unique_ptr<yyjson_mut_doc, json_mut_context_deleter>;

    class json_document_writer {
        json_mut_doc doc_;
        yyjson_mut_val* root_{nullptr};

    public:
        class object_proxy;
        class array_proxy;
        class key_proxy;

        json_document_writer() noexcept;
        json_document_writer(std::initializer_list<json_pair> init) noexcept;
        json_document_writer(std::initializer_list<json_value_builder> read_doc) noexcept;

        // Allow copy from existing json_document.
        explicit json_document_writer(const json_document& read_doc) noexcept;
        explicit json_document_writer(json_document&& read_doc) noexcept;

        [[nodiscard]] key_proxy operator[](std::string_view key) noexcept;

        object_proxy object(std::string_view key) noexcept;
        array_proxy array(std::string_view key) noexcept;

        bool rename(std::string_view old_key, std::string_view new_key) noexcept;
        bool erase(std::string_view key) noexcept;

        [[nodiscard]] Expected<std::string, json_write_error> build(json_write_flag flag = YYJSON_WRITE_PRETTY) const noexcept;

        // Nested Proxy: Key Value Builder Assignment
        class key_proxy {
            yyjson_mut_doc* doc_{nullptr};
            yyjson_mut_val* root_{nullptr};
            std::string_view key_;

        public:
            key_proxy(yyjson_mut_doc* doc, yyjson_mut_val* root, std::string_view key) noexcept;

            template <JsonExtractable T>
            void operator=(T&& value) &&;
            void operator=(json_value_builder value) &&;
            void operator=(const object_proxy& value) &&;
            void operator=(const array_proxy& value) &&;
            // Reflectable structs / containers / maps / optionals: deep-copied into the document.
            template <JsonMappable T>
            void operator=(const T& value) &&;
        };

        // Nested Proxy: Object Context
        class object_proxy {
            yyjson_mut_doc* doc_{nullptr};
            yyjson_mut_val* obj_{nullptr};

            yyjson_mut_val* create_string_val(std::string_view sv) noexcept;

        public:
            object_proxy(yyjson_mut_doc* doc, yyjson_mut_val* obj) noexcept;

            [[nodiscard]] yyjson_mut_val* raw() const noexcept;

            [[nodiscard]] key_proxy operator[](std::string_view key) noexcept;

            object_proxy object(std::string_view key) noexcept;
            array_proxy array(std::string_view key) noexcept;

            template <JsonExtractable T>
            object_proxy& set(std::string_view key, T&& value) noexcept;
            object_proxy& set(std::string_view key, json_value_builder value) noexcept;
            object_proxy& set(std::string_view key, const object_proxy& value) noexcept;
            object_proxy& set(std::string_view key, const array_proxy& value) noexcept;
            template <JsonMappable T>
            object_proxy& set(std::string_view key, const T& value);

            template <JsonExtractable T>
            object_proxy& set_copy(std::string_view key, T&& value) noexcept;
            object_proxy& set_copy(std::string_view key, json_value value) noexcept;
            object_proxy& merge_copy(json_value obj) noexcept;
        };

        // Nested Proxy: Array Context
        class array_proxy {
            yyjson_mut_doc* doc_{nullptr};
            yyjson_mut_val* arr_{nullptr};

        public:
            array_proxy(yyjson_mut_doc* doc, yyjson_mut_val* arr) noexcept;

            [[nodiscard]] yyjson_mut_val* raw() const noexcept;

            object_proxy push_back_object() noexcept;
            array_proxy push_back_array() noexcept;

            template <JsonExtractable T>
            array_proxy& push_back(T&& value) noexcept;
            array_proxy& push_back(json_value_builder value) noexcept;
            array_proxy& push_back(const object_proxy& value) noexcept;
            array_proxy& push_back(const array_proxy& value) noexcept;
            template <JsonMappable T>
            array_proxy& push_back(const T& value);

            template <JsonExtractable T>
            array_proxy& push_back_copy(T&& value) noexcept;
            array_proxy& push_back_copy(json_value value) noexcept;
        };

        // Root = the mapped value (object for reflectable structs/maps, array for ranges).
        template <JsonMappable T>
        [[nodiscard]] static json_document_writer from(const T& value);

        [[nodiscard]] object_proxy as_object() noexcept;
        [[nodiscard]] array_proxy as_array() noexcept;

        private:
            static yyjson_mut_val* create_node_from_builder(yyjson_mut_doc* doc, const json_value_builder& builder) noexcept;
    };

    // ######## SCHEMA: free functions ########

    // Build `v` inside an existing yyjson_mut_doc. nullptr on allocation failure.
    template <typename T>
    [[nodiscard]] yyjson_mut_val* json_dump_to(yyjson_mut_doc* doc, const T& v);

    template <typename T>
    [[nodiscard]] Expected<std::string, json_write_error> json_dump(const T& v, json_write_flag flag = YYJSON_WRITE_NOFLAG);

    // Difference between json_dump:
    // json_dump dumps .optional() (optional fields, whether that's assignable or optional<T>)
    // to the JSON field regardless. json_dump_sparse is the recommended approach if you want to omit optional fields in the JSON string.
    template <typename T>
    Expected<std::string, json_write_error> json_dump_sparse(const T& v, json_write_flag flag = YYJSON_WRITE_NOFLAG);

    template <typename T>
    [[nodiscard]] Expected<T, json_load_error> json_load(json_value root);

    template <typename T>
    [[nodiscard]] Expected<T, json_load_error> json_load(const json_document& doc);

    template <typename T>
    [[nodiscard]] Expected<T, json_load_error> json_load(std::string_view text, json_read_flag flag = YYJSON_READ_ALLOW_COMMENTS | YYJSON_READ_ALLOW_TRAILING_COMMAS);

    namespace json_types {
        using object = json_value_builder::object_type;   // initializer_list<json_pair>
        using array  = json_value_builder::array_type;    // initializer_list<json_value_builder>
    }
};

// ============================================================================
//  Schema macros (optional sugar). Need a conforming preprocessor (__VA_OPT__):
//  MSVC requires /Zc:preprocessor. Up to 64 fields; Type must not contain top-level
//  commas. For per-field options (.optional()) write the hook by hand.
// ============================================================================

#define CDY_JSON_PP_PARENS ()
#define CDY_JSON_PP_EXPAND(...)  CDY_JSON_PP_EXPAND3(CDY_JSON_PP_EXPAND3(CDY_JSON_PP_EXPAND3(CDY_JSON_PP_EXPAND3(__VA_ARGS__))))
#define CDY_JSON_PP_EXPAND3(...) CDY_JSON_PP_EXPAND2(CDY_JSON_PP_EXPAND2(CDY_JSON_PP_EXPAND2(CDY_JSON_PP_EXPAND2(__VA_ARGS__))))
#define CDY_JSON_PP_EXPAND2(...) CDY_JSON_PP_EXPAND1(CDY_JSON_PP_EXPAND1(CDY_JSON_PP_EXPAND1(CDY_JSON_PP_EXPAND1(__VA_ARGS__))))
#define CDY_JSON_PP_EXPAND1(...) __VA_ARGS__

#define CDY_JSON_PP_FOR_EACH(macro, ctx, ...) \
    __VA_OPT__(CDY_JSON_PP_EXPAND(CDY_JSON_PP_FOR_EACH_HELPER(macro, ctx, __VA_ARGS__)))
#define CDY_JSON_PP_FOR_EACH_HELPER(macro, ctx, a, ...) \
    macro(ctx, a) __VA_OPT__(, CDY_JSON_PP_FOR_EACH_AGAIN CDY_JSON_PP_PARENS (macro, ctx, __VA_ARGS__))
#define CDY_JSON_PP_FOR_EACH_AGAIN() CDY_JSON_PP_FOR_EACH_HELPER

// One field, required:  CDY_JSON_FIELD(Player, hp)  ==  json_field("hp", &Player::hp)
#define CDY_JSON_FIELD(Type, member) ::CDY::utils::json_field(#member, &Type::member)

#define CDY_JSON_DETAIL_SCHEMA_FN(Type, ...) \
    constexpr auto _CDY_to_json_schema(::CDY::utils::json_tag<Type>) noexcept { \
        return ::CDY::utils::json_schema{ CDY_JSON_PP_FOR_EACH(CDY_JSON_FIELD, Type, __VA_ARGS__) }; \
    }

// Namespace scope, in the same namespace as Type (non-intrusive, public members only).
#define CDY_JSON_SCHEMA(Type, ...)        CDY_JSON_DETAIL_SCHEMA_FN(Type, __VA_ARGS__)
// Inside the class body (hidden friend: sees private members, never pollutes the namespace).
#define CDY_JSON_SCHEMA_FRIEND(Type, ...) friend CDY_JSON_DETAIL_SCHEMA_FN(Type, __VA_ARGS__)


#include "json.inl"

#endif /* CDY_JSON_DEFINED */
