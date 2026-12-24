#ifndef CDY_JSON_IMPL_DEFINED
#define CDY_JSON_IMPL_DEFINED

namespace CDY::utils {

    // ######## SCHEMA ENGINE: encode / decode ########
    namespace detail {

        // Encode: C++ value -> yyjson_mut_val* owned by `doc` (nullptr on allocation failure).
        template <typename T>
        [[nodiscard]] yyjson_mut_val* json_encode(yyjson_mut_doc* doc, const T& v, bool sparse = false) {
            using U = std::remove_cvref_t<T>;

            if constexpr (JsonReflectable<U>) {
               yyjson_mut_val* obj = yyjson_mut_obj(doc);
               if (!obj) return nullptr;

               // Reference: full encoding of a default-constructed U.
               yyjson_mut_val* ref = nullptr;
               if constexpr (std::default_initializable<U>) {
                   if (sparse) {
                       ref = ::CDY::utils::detail::json_encode(doc, U{}, false);
                       if (!ref) return nullptr;
                   }
               }
           
               bool ok = true;
               json_for_each_field(v, [&](const auto& f, const auto& m) {
                   using M = std::remove_cvref_t<decltype(m)>;
                   if (!ok) return;
                   if constexpr (is_optional<M>::value) {
                       if (!m.has_value()) return;
                   }
               
                   yyjson_mut_val* val = ::CDY::utils::detail::json_encode(doc, m, sparse);
                   if (!val) { ok = false; return; }
               
                   if (sparse && ref) {
                       if (yyjson_mut_val* def = yyjson_mut_obj_getn(ref, f.name.data(), f.name.size())) {
                           // Compare the *unpruned* encoding with the default's.
                           yyjson_mut_val* full = JsonReflectable<M>
                               ? ::CDY::utils::detail::json_encode(doc, m, false)
                               : val;
                           if (!full) { ok = false; return; }
                           if (yyjson_mut_equals(full, def)) return;   // same as default -> omit
                       }
                   }
               
                   yyjson_mut_val* key = yyjson_mut_strn(doc, f.name.data(), f.name.size());
                   ok = key && yyjson_mut_obj_add(obj, key, val);
               });
               return ok ? obj : nullptr;
            }   else if constexpr (std::same_as<U, json_value>) {
                return v ? yyjson_val_mut_copy(doc, v.raw()) : yyjson_mut_null(doc);

            } else if constexpr (std::same_as<U, bool>) {
                return yyjson_mut_bool(doc, v);

            } else if constexpr (std::integral<U>) {
                if constexpr (std::is_signed_v<U>) return yyjson_mut_sint(doc, static_cast<std::int64_t>(v));
                else                               return yyjson_mut_uint(doc, static_cast<std::uint64_t>(v));

            } else if constexpr (std::is_enum_v<U>) {
                return ::CDY::utils::detail::json_encode(doc, static_cast<std::underlying_type_t<U>>(v));

            } else if constexpr (std::floating_point<U>) {
#if defined(YYJSON_VERSION_HEX) && YYJSON_VERSION_HEX >= 0x000B00
                // float -> double would print 0.1f as 0.10000000149011612; use the float writer.
                if constexpr (std::same_as<U, float>) return yyjson_mut_float(doc, v);
                else                                  return yyjson_mut_real(doc, static_cast<double>(v));
#else
                return yyjson_mut_real(doc, static_cast<double>(v));
#endif

            } else if constexpr (JsonStringLike<U>) {
                const std::string_view sv{v};
                // yyjson rejects a null pointer even for len 0 (default-constructed string_view!)
                return yyjson_mut_strncpy(doc, sv.empty() ? "" : sv.data(), sv.size());

            } else if constexpr (is_optional<U>::value) {
                return v ? ::CDY::utils::detail::json_encode(doc, *v) : yyjson_mut_null(doc);

            } else if constexpr (JsonMapLike<U>) {
                static_assert(JsonStringLike<typename U::key_type>, "CDY json: map keys must be string-like");
                yyjson_mut_val* obj = yyjson_mut_obj(doc);
                if (!obj) return nullptr;
                for (const auto& [k, m] : v) {
                    const std::string_view ks{k};
                    // Dynamic key: must be copied (the writer's set() borrows keys and would dangle).
                    yyjson_mut_val* key = yyjson_mut_strncpy(doc, ks.empty() ? "" : ks.data(), ks.size());
                    yyjson_mut_val* val = ::CDY::utils::detail::json_encode(doc, m);
                    if (!key || !val || !yyjson_mut_obj_add(obj, key, val)) return nullptr;
                }
                return obj;

            } else if constexpr (std::ranges::input_range<const U>) {
                yyjson_mut_val* arr = yyjson_mut_arr(doc);
                if (!arr) return nullptr;
                for (auto&& e : v) {
                    yyjson_mut_val* val = ::CDY::utils::detail::json_encode(doc, e);
                    if (!val || !yyjson_mut_arr_append(arr, val)) return nullptr;
                }
                return arr;

            } else {
                static_assert(json_always_false<U>,
                    "CDY json: type is not serialisable. Supported: bool, integers, enums, floats, "
                    "string-likes, std::optional, maps with string keys, ranges, json_value, and "
                    "types with an ADL _CDY_to_json_schema(json_tag<T>) hook.");
                return nullptr;
            }
        }

        // Decode: json_value -> C++ value. false => `err` filled; each caller prepends its own
        // path segment while unwinding (zero cost on success).
        inline bool json_fail(json_load_error& e, json_load_error::code_t c, const char* d) noexcept {
            e.code = c; e.detail = d; e.path.clear(); e.pos = 0;
            return false;
        }

        template <typename T>
        bool json_decode(json_value src, T& out, json_load_error& err) {
            using enum json_load_error::code_t;
            using U = std::remove_cvref_t<T>;
            yyjson_val* const r = src.raw();

            if constexpr (JsonReflectable<U>) {
                if (!src.is_object()) return json_fail(err, type_mismatch, "expected object");
                bool ok = true;
                json_for_each_field(out, [&](const auto& f, auto& m) {
                    if (!ok) return;
                    using M = std::remove_reference_t<decltype(m)>;
                    static_assert(!std::is_const_v<M>, "CDY json: cannot load into a const member");

                    const json_value fv = src[f.name];
                    if (!fv) {
                        if constexpr (is_optional<M>::value) return;
                        if (f.is_optional) return;
                        ok = json_fail(err, missing_field, "missing required field");
                        err.path.assign(1, '.').append(f.name);
                        return;
                    }
                    if (!::CDY::utils::detail::json_decode(fv, m, err)) {
                        err.path.insert(0, std::string{"."}.append(f.name));
                        ok = false;
                    }
                });
                return ok;

            } else if constexpr (std::same_as<U, bool>) {
                if (!yyjson_is_bool(r)) return json_fail(err, type_mismatch, "expected boolean");
                out = yyjson_get_bool(r);
                return true;

            } else if constexpr (std::integral<U>) {
                switch (json_read_integer(r, out)) {
                    case json_int_result::ok:           return true;
                    case json_int_result::out_of_range: return json_fail(err, out_of_range, "integer out of range");
                    default:                            return json_fail(err, type_mismatch, "expected integer");
                }

            } else if constexpr (std::is_enum_v<U>) {
                std::underlying_type_t<U> raw{};
                if (!::CDY::utils::detail::json_decode(src, raw, err)) return false;
                out = static_cast<U>(raw);      // not validated against enumerators (no reflection)
                return true;

            } else if constexpr (std::floating_point<U>) {
                if (!yyjson_is_num(r)) return json_fail(err, type_mismatch, "expected number");
                const double d = yyjson_get_num(r);
                if constexpr (std::same_as<U, float>) {
                    if (std::isfinite(d) && !std::isfinite(static_cast<float>(d)))
                        return json_fail(err, out_of_range, "number out of range for float");
                }
                out = static_cast<U>(d);
                return true;

            } else if constexpr (std::same_as<U, std::string>) {
                if (!yyjson_is_str(r)) return json_fail(err, type_mismatch, "expected string");
                out.assign(yyjson_get_str(r), yyjson_get_len(r));
                return true;

            } else if constexpr (is_optional<U>::value) {
                if (yyjson_is_null(r)) { out.reset(); return true; }
                auto& inner = out.emplace();
                if (!::CDY::utils::detail::json_decode(src, inner, err)) { out.reset(); return false; }
                return true;

            } else if constexpr (JsonMapLike<U>) {
                static_assert(std::constructible_from<typename U::key_type, std::string_view>,
                              "CDY json: map key must be constructible from std::string_view");
                if (!src.is_object()) return json_fail(err, type_mismatch, "expected object");
                out.clear();
                for (const auto& [k, v] : src.object()) {
                    typename U::mapped_type m{};
                    if (!::CDY::utils::detail::json_decode(v, m, err)) {
                        err.path.insert(0, std::string{"."}.append(k));
                        return false;
                    }
                    out.insert_or_assign(typename U::key_type(k), std::move(m));   // duplicate keys: last wins
                }
                return true;

            } else if constexpr (is_std_array<U>::value) {
                if (!src.is_array()) return json_fail(err, type_mismatch, "expected array");
                const json_array arr = src.as_array();
                if (arr.size() != std::tuple_size_v<U>) return json_fail(err, size_mismatch, "array length mismatch");
                std::size_t i = 0;
                for (const json_value e : arr) {
                    if (!::CDY::utils::detail::json_decode(e, out[i], err)) {
                        err.path.insert(0, "[" + std::to_string(i) + "]");
                        return false;
                    }
                    ++i;
                }
                return true;

            } else if constexpr (requires { typename U::value_type; out.push_back(std::declval<typename U::value_type>()); }) {
                if (!src.is_array()) return json_fail(err, type_mismatch, "expected array");
                const json_array arr = src.as_array();
                out.clear();
                if constexpr (requires { out.reserve(std::size_t{}); }) out.reserve(arr.size());
                std::size_t i = 0;
                for (const json_value e : arr) {
                    typename U::value_type tmp{};
                    if (!::CDY::utils::detail::json_decode(e, tmp, err)) {
                        err.path.insert(0, "[" + std::to_string(i) + "]");
                        return false;
                    }
                    out.push_back(std::move(tmp));
                    ++i;
                }
                return true;

            } else if constexpr (requires { typename U::key_type; typename U::value_type; out.insert(std::declval<typename U::value_type>()); }) {
                if (!src.is_array()) return json_fail(err, type_mismatch, "expected array");   // set-like
                out.clear();
                std::size_t i = 0;
                for (const json_value e : src.as_array()) {
                    typename U::value_type tmp{};
                    if (!::CDY::utils::detail::json_decode(e, tmp, err)) {
                        err.path.insert(0, "[" + std::to_string(i) + "]");
                        return false;
                    }
                    out.insert(std::move(tmp));
                    ++i;
                }
                return true;

            } else {
                static_assert(json_always_false<U>,
                    "CDY json: type is not loadable. Supported: bool, integers, enums, floats, std::string, "
                    "std::optional, maps with string keys, std::array, push_back-able and set-like containers, "
                    "and types with an ADL _CDY_to_json_schema(json_tag<T>) hook. "
                    "(string_view / json_value are deliberately unsupported: they would borrow from the source document.)");
                return false;
            }
        }
        template <typename T>
        Expected<std::string, json_write_error> json_dump_impl(const T& v, json_write_flag flag, bool sparse) {
            json_mut_doc doc{ yyjson_mut_doc_new(nullptr) };
            yyjson_mut_val* root = doc ? json_encode(doc.get(), v, sparse) : nullptr;
            if (!root)
                return Unexpected{ json_write_error{ YYJSON_WRITE_ERROR_MEMORY_ALLOCATION, "Memory allocation failed" } };
            yyjson_mut_doc_set_root(doc.get(), root);

            json_write_error err{};
            std::size_t len = 0;
            char* out = yyjson_mut_write_opts(doc.get(), flag, nullptr, &len, &err);
            if (!out) return Unexpected{ err };
            std::string result(out, len);
            std::free(out);
            return result;
        }
    } // namespace detail

    // Build `v` inside an existing yyjson_mut_doc (e.g. to attach under another tree). nullptr on OOM.
    template <typename T>
    yyjson_mut_val* json_dump_to(yyjson_mut_doc* doc, const T& v) {
        return detail::json_encode(doc, v);
    }

    template <typename T>
    Expected<std::string, json_write_error> json_dump(const T& v, json_write_flag flag) {
        return detail::json_dump_impl(v, flag, false);
    }
    // Omits every field equal to its default (and sub-objects that end up empty).
    template <typename T>
    Expected<std::string, json_write_error> json_dump_sparse(const T& v, json_write_flag flag) {
        return detail::json_dump_impl(v, flag, true);
    }

    // T must be default-constructible; members that are absent and marked .optional() keep
    // whatever their default member initialiser gave them.
    template <typename T>
    Expected<T, json_load_error> json_load(json_value root) {
        static_assert(std::default_initializable<T>, "CDY json: json_load<T> needs a default-constructible T");
        T out{};
        json_load_error err{};
        if (!detail::json_decode(root, out, err)) {
            err.path.insert(0, "$");
            return Unexpected{ std::move(err) };
        }
        return out;
    }

    template <typename T>
    Expected<T, json_load_error> json_load(const json_document& doc) {
        return json_load<T>(doc.root());
    }

    template <typename T>
    Expected<T, json_load_error> json_load(std::string_view text, json_read_flag flag) {
        auto doc = json_document::from_string(text, flag);
        if (!doc) {
            const auto& e = doc.error();
            return Unexpected{ json_load_error{ json_load_error::code_t::parse_error, {}, e.msg, e.pos } };
        }
        return json_load<T>(doc.value().root());    // T owns all its data; the doc can die
    }

    // ######## JSON READ-ONLY ########
    inline void json_context_deleter::operator()(yyjson_doc* doc) const noexcept {
        if (doc) {
            yyjson_doc_free(doc);
        }
    }


    // ######## json_value Member Implementation ########
    inline json_value json_value::operator[](std::string_view key) const noexcept {
        if (!val_ || !yyjson_is_obj(val_)) return json_value{nullptr};
        return json_value{yyjson_obj_getn(val_, key.data(), key.size())};
    }

    inline json_value json_value::operator[](size_t index) const noexcept {
        if (!val_ || !yyjson_is_arr(val_)) return json_value{nullptr};
        return json_value{yyjson_arr_get(val_, index)};
    }

    inline Expected<std::string, json_write_error> json_value::to_string(json_write_flag flag) const {
        if (!val_) return Unexpected{ json_write_error { YYJSON_WRITE_ERROR_INVALID_STRING, "Invalid internal value pointer" } };

        size_t len = 0;
        yyjson_write_err err;
        char* json_str = yyjson_val_write_opts(val_, flag, nullptr, &len, &err);

        if (!json_str) {
            return Unexpected { err };
        }

        std::string result(json_str, len);

        free(json_str);

        return result;
    }

    // =========================================================================
    // Array Iterator & Range
    // =========================================================================
    inline json_value::array_iterator::array_iterator(yyjson_val* arr) noexcept {
        if (arr && yyjson_is_arr(arr)) {
            yyjson_arr_iter_init(arr, &iter_);
            current_ = json_value{yyjson_arr_iter_next(&iter_)};
        }
    }

    inline json_value::array_iterator& json_value::array_iterator::operator++() noexcept {
        current_ = json_value{yyjson_arr_iter_next(&iter_)};
        return *this;
    }

    inline bool json_value::array_iterator::operator==(const array_iterator& other) const noexcept {
        return current_.raw() == other.current_.raw();
    }

    inline bool json_value::array_iterator::operator!=(const array_iterator& other) const noexcept {
        return !(*this == other);
    }

    inline json_array  json_value::as_array()  const noexcept { return json_array{val_}; }
    inline json_array  json_value::array()     const noexcept { return json_array{val_}; }

    inline json_array::iterator  json_array::begin()  const noexcept { return iterator{arr_}; }
    inline json_array::iterator  json_array::end()    const noexcept { return iterator{}; }

    // =========================================================================
    // Object Iterator & Range
    // =========================================================================
    inline json_value::object_iterator::object_iterator(yyjson_val* obj) noexcept {
        if (obj && yyjson_is_obj(obj)) {
            yyjson_obj_iter_init(obj, &iter_);
            fetch_next();
        }
    }

    inline void json_value::object_iterator::fetch_next() noexcept {
        yyjson_val* key_val = yyjson_obj_iter_next(&iter_);
        if (key_val) {
            std::string_view key{yyjson_get_str(key_val), yyjson_get_len(key_val)};
            current_ = element{key, json_value{yyjson_obj_iter_get_val(key_val)}};
        } else {
            current_ = element{{}, json_value{nullptr}};
        }
    }

    inline json_value::object_iterator& json_value::object_iterator::operator++() noexcept {
        fetch_next();
        return *this;
    }

    inline bool json_value::object_iterator::operator==(const object_iterator& other) const noexcept {
        return current_.value.raw() == other.current_.value.raw();
    }

    inline bool json_value::object_iterator::operator!=(const object_iterator& other) const noexcept {
        return !(*this == other);
    }
    inline json_object json_value::as_object() const noexcept { return json_object{val_}; }
    inline json_object json_value::object()    const noexcept { return json_object{val_}; }

    inline json_object::iterator json_object::begin() const noexcept { return iterator{obj_}; }
    inline json_object::iterator json_object::end()   const noexcept { return iterator{}; }

    // json_document Implementation

    inline Expected<json_document, json_read_error> json_document::from_string(std::string_view json_data, json_read_flag flag) noexcept {
        yyjson_read_err err;

        // yyjson_read takes pointer + length, so string_view works natively
        yyjson_doc* raw_doc = yyjson_read_opts(const_cast<char*>(json_data.data()), json_data.size(), flag, nullptr, &err);

        if (!raw_doc) {
            return Unexpected{ json_read_error{ err.code, err.msg, err.pos } };
        }

        return json_document{ json_doc{raw_doc} };
    }

    inline Expected<json_document, json_read_error> json_document::from_file(std::string_view path, json_read_flag flag) noexcept {
        yyjson_read_err err;
        yyjson_doc* raw_doc = yyjson_read_file(std::string{path}.c_str(), flag, nullptr, &err);   // C API needs a NUL-terminated path

        if (!raw_doc) {
            return Unexpected{ json_read_error{ err.code, err.msg, err.pos } };
        }

        return json_document{ json_doc{raw_doc} };
    }

    inline json_value json_document::root() const noexcept {
        return json_value{yyjson_doc_get_root(document.get())};
    }

    inline json_value json_document::operator[](std::string_view key) const noexcept {
        return root()[key];
    }

    inline json_value json_document::operator[](size_t index) const noexcept {
        return root()[index];
    }

    inline json_array  json_document::array()  const noexcept { return root().as_array(); }
    inline json_object json_document::object() const noexcept { return root().as_object(); }

    inline Expected<std::string, json_write_error> json_document::to_string(json_write_flag flag) const {
        return root().to_string(flag);
    }

    inline std::optional<json_write_error> json_document::save_to_file(std::string_view path, json_write_flag flag) const noexcept {
        if (!document) return json_write_error { YYJSON_WRITE_ERROR_INVALID_PARAMETER, "Invalid document (nullptr detected)"};
        
        yyjson_write_err err;
        bool success = yyjson_write_file(std::string{path}.c_str(), document.get(), flag, nullptr, &err);
        if(!success) return err;
        return std::nullopt;
    }

    // ######## JSON WRITERS ########


    inline void json_mut_context_deleter::operator()(yyjson_mut_doc* doc) const noexcept {
        if (doc) {
            yyjson_mut_doc_free(doc);
        }
    }

    // Nested definitions

    inline json_document_writer::key_proxy::key_proxy(yyjson_mut_doc* doc, yyjson_mut_val* root, std::string_view key) noexcept : doc_(doc), root_(root), key_(key) {}

    inline void json_document_writer::key_proxy::operator=(json_value_builder value) && {
        object_proxy{doc_, root_}.set(key_, value);
    }

    inline void json_document_writer::key_proxy::operator=(const object_proxy& value) && {
        object_proxy{doc_, root_}.set(key_, value);
    }

    inline void json_document_writer::key_proxy::operator=(const array_proxy& value) && {
        object_proxy{doc_, root_}.set(key_, value);
    }


    inline json_document_writer::object_proxy::object_proxy(yyjson_mut_doc* doc, yyjson_mut_val* obj) noexcept : doc_(doc), obj_(obj) {}
    inline yyjson_mut_val* json_document_writer::object_proxy::raw() const noexcept {
        return obj_;
    }
    inline yyjson_mut_val* json_document_writer::object_proxy::create_string_val(std::string_view sv) noexcept {
        return yyjson_mut_strncpy(doc_, sv.data(), sv.size());
    }

    inline json_document_writer::key_proxy json_document_writer::object_proxy::operator[](std::string_view key) noexcept {
        return key_proxy{doc_, obj_, key};
    }

    inline json_document_writer::object_proxy json_document_writer::object_proxy::object(std::string_view key) noexcept {
        yyjson_mut_val* child = yyjson_mut_obj(doc_);
        yyjson_mut_obj_add(obj_, yyjson_mut_strn(doc_, key.data(), key.size()), child);
        return object_proxy{doc_, child};
    }

    inline json_document_writer::array_proxy json_document_writer::object_proxy::array(std::string_view key) noexcept {
        yyjson_mut_val* child = yyjson_mut_arr(doc_);
        yyjson_mut_obj_add(obj_, yyjson_mut_strn(doc_, key.data(), key.size()), child);
        return array_proxy{doc_, child};
    }

    inline json_document_writer::object_proxy& json_document_writer::object_proxy::set(std::string_view key, json_value_builder value) noexcept {
        if (!doc_ || !obj_) return *this;
        yyjson_mut_val* val_node = create_node_from_builder(doc_, value);
        yyjson_mut_obj_add(obj_, yyjson_mut_strn(doc_, key.data(), key.size()), val_node);
        return *this;
    }

    inline json_document_writer::object_proxy& json_document_writer::object_proxy::set(std::string_view key, const object_proxy& value) noexcept {
        if (!doc_ || !obj_) return *this;
        yyjson_mut_obj_add(obj_, yyjson_mut_strn(doc_, key.data(), key.size()), value.raw());
        return *this;
    }

    inline json_document_writer::object_proxy& json_document_writer::object_proxy::set(std::string_view key, const array_proxy& value) noexcept {
        if (!doc_ || !obj_) return *this;
        yyjson_mut_obj_add(obj_, yyjson_mut_strn(doc_, key.data(), key.size()), value.raw());
        return *this;
    }

    inline json_document_writer::object_proxy& json_document_writer::object_proxy::set_copy(std::string_view key, json_value value) noexcept {
        if (!doc_ || !obj_ || !value.raw()) return *this;
        yyjson_mut_val* val_node = yyjson_val_mut_copy(doc_, value.raw());
        yyjson_mut_obj_add(obj_, yyjson_mut_strn(doc_, key.data(), key.size()), val_node);
        return *this;
    }

    inline json_document_writer::object_proxy& json_document_writer::object_proxy::merge_copy(json_value obj) noexcept {
        if (!doc_ || !obj_) return *this;
        for (const auto& [key, val] : obj.object()) {
            set_copy(key, val);
        }
        return *this;
    }

    inline json_document_writer::array_proxy::array_proxy(yyjson_mut_doc* doc, yyjson_mut_val* arr) noexcept : doc_(doc), arr_(arr) {}
    inline yyjson_mut_val* json_document_writer::array_proxy::raw() const noexcept { return arr_; }

    inline json_document_writer::object_proxy json_document_writer::array_proxy::push_back_object() noexcept {
        yyjson_mut_val* child = yyjson_mut_obj(doc_);
        yyjson_mut_arr_append(arr_, child);
        return object_proxy{doc_, child};
    }

    inline json_document_writer::array_proxy json_document_writer::array_proxy::push_back_array() noexcept {
        yyjson_mut_val* child = yyjson_mut_arr(doc_);
        yyjson_mut_arr_append(arr_, child);
        return array_proxy{doc_, child};
    }

    inline json_document_writer::array_proxy& json_document_writer::array_proxy::push_back(json_value_builder value) noexcept {
        if (!doc_ || !arr_) return *this;
        yyjson_mut_arr_append(arr_, create_node_from_builder(doc_, value));
        return *this;
    }

    inline json_document_writer::array_proxy& json_document_writer::array_proxy::push_back(const object_proxy& value) noexcept {
        if (!doc_ || !arr_) return *this;
        yyjson_mut_arr_append(arr_, value.raw());
        return *this;
    }

    inline json_document_writer::array_proxy& json_document_writer::array_proxy::push_back(const array_proxy& value) noexcept {
        if (!doc_ || !arr_) return *this;
        yyjson_mut_arr_append(arr_, value.raw());
        return *this;
    }

    inline json_document_writer::array_proxy& json_document_writer::array_proxy::push_back_copy(json_value value) noexcept {
        if (!doc_ || !arr_ || !value.raw()) return *this;
        yyjson_mut_arr_append(arr_, yyjson_val_mut_copy(doc_, value.raw()));
        return *this;
    }

    // ##### Parent Definitions: json_document_writer ######
    inline json_document_writer::json_document_writer() noexcept
        : doc_(yyjson_mut_doc_new(nullptr)) {
        if (doc_) {
            root_ = yyjson_mut_obj(doc_.get());
            yyjson_mut_doc_set_root(doc_.get(), root_);
        }
    }

    inline json_document_writer::json_document_writer(const json_document& read_doc) noexcept
        : doc_(yyjson_doc_mut_copy(read_doc.raw(), nullptr)) {
        if (doc_) {
            root_ = yyjson_mut_doc_get_root(doc_.get());
        }
    }

    inline json_document_writer::json_document_writer(json_document&& read_doc) noexcept
        : doc_(yyjson_doc_mut_copy(read_doc.raw(), nullptr)) {
        if (doc_) {
            root_ = yyjson_mut_doc_get_root(doc_.get());
        }
    }

    // ###### Writer Implementations ######

    inline json_document_writer::key_proxy json_document_writer::operator[](std::string_view key) noexcept {
        return key_proxy{doc_.get(), root_, key};
    }

    inline json_document_writer::object_proxy json_document_writer::object(std::string_view key) noexcept {
        yyjson_mut_val* child_obj = yyjson_mut_obj(doc_.get());
        yyjson_mut_obj_add(root_, yyjson_mut_strn(doc_.get(), key.data(), key.size()), child_obj);
        return object_proxy{doc_.get(), child_obj};
    }

    inline json_document_writer::array_proxy json_document_writer::array(std::string_view key) noexcept {
        yyjson_mut_val* child_arr = yyjson_mut_arr(doc_.get());
        yyjson_mut_obj_add(root_, yyjson_mut_strn(doc_.get(), key.data(), key.size()), child_arr);
        return array_proxy{doc_.get(), child_arr};
    }

    inline bool json_document_writer::rename(std::string_view old_key, std::string_view new_key) noexcept {
        return yyjson_mut_obj_rename_keyn(
              doc_.get(), root_, old_key.data(), old_key.size(),
              new_key.data(), new_key.size());
    }

    inline bool json_document_writer::erase(std::string_view key) noexcept {
        return yyjson_mut_obj_remove_keyn(root_, key.data(), key.size());
    }

    inline json_document_writer::object_proxy json_document_writer::as_object() noexcept {
        return object_proxy{doc_.get(), root_};
    }

    inline json_document_writer::array_proxy json_document_writer::as_array() noexcept {
        return array_proxy{doc_.get(), root_};
    }

    inline Expected<std::string, json_write_error> json_document_writer::build(json_write_flag flag) const noexcept {
        json_write_error err{};
        size_t len = 0;
        char* json_str = yyjson_mut_write_opts(doc_.get(), flag, nullptr, &len, &err);

        if (!json_str) {
            return Unexpected<json_write_error>{err};
        }

        std::string result(json_str, len);
        std::free(json_str);
        return result;
    }

    // For initializer list support.
    inline json_document_writer::json_document_writer(std::initializer_list<json_pair> init) noexcept 
        : doc_(yyjson_mut_doc_new(nullptr)) {
        if (doc_) {
            root_ = yyjson_mut_obj(doc_.get());
            for (const auto& [key, value] : init) {
                yyjson_mut_val* key_node = yyjson_mut_strncpy(doc_.get(), key.data(), key.size());
                yyjson_mut_val* val_node = create_node_from_builder(doc_.get(), value);
                yyjson_mut_obj_add(root_, key_node, val_node);
            }
            yyjson_mut_doc_set_root(doc_.get(), root_);
        }
    }

    // Array Root Constructor: { val1, val2, val3 }
    inline json_document_writer::json_document_writer(std::initializer_list<json_value_builder> init) noexcept 
        : doc_(yyjson_mut_doc_new(nullptr)) {
        if (doc_) {
            root_ = yyjson_mut_arr(doc_.get());
            for (const auto& elem : init) {
                yyjson_mut_arr_append(root_, create_node_from_builder(doc_.get(), elem));
            }
            yyjson_mut_doc_set_root(doc_.get(), root_);
        }
    }

    // Template Implementations

    template <JsonExtractable T>
    void json_document_writer::key_proxy::operator=(T&& value) && {
        json_document_writer::object_proxy obj{doc_, root_};
        obj.set(key_, std::forward<T>(value));
    }

    // borrow: keep string alive
    template <JsonExtractable T>
    json_document_writer::object_proxy& json_document_writer::object_proxy::set(std::string_view key, T&& value) noexcept {
        if (!doc_ || !obj_) return *this;

        yyjson_mut_val* val_node = nullptr;
        using DecayedT = std::decay_t<T>;

        if constexpr (std::same_as<DecayedT, bool>) {
            val_node = yyjson_mut_bool(doc_, value);
        } else if constexpr (std::is_signed_v<DecayedT> && std::integral<DecayedT>) {
            val_node = yyjson_mut_sint(doc_, static_cast<int64_t>(value));
        } else if constexpr (std::is_unsigned_v<DecayedT> && std::integral<DecayedT>) {
            val_node = yyjson_mut_uint(doc_, static_cast<uint64_t>(value));
        } else if constexpr (std::floating_point<DecayedT>) {
            val_node = yyjson_mut_real(doc_, static_cast<double>(value));
        } else if constexpr (std::convertible_to<T, std::string_view>) {
            std::string_view sv{value};
            val_node = yyjson_mut_strn(doc_, sv.data(), sv.size());
        }

        if (val_node) {
            yyjson_mut_obj_add(obj_, yyjson_mut_strn(doc_, key.data(), key.size()), val_node);
        }
        return *this;
    }
    template <JsonExtractable T>
    json_document_writer::object_proxy& json_document_writer::object_proxy::set_copy(std::string_view key, T&& value) noexcept {
        if (!doc_ || !obj_) return *this;

        yyjson_mut_val* val_node = nullptr;

        if constexpr (std::convertible_to<T, std::string_view>) {
            val_node = create_string_val(std::string_view{value});
        } else {
            return set(key, std::forward<T>(value));
        }

        if (val_node) {
            yyjson_mut_obj_add(obj_, yyjson_mut_strn(doc_, key.data(), key.size()), val_node);
        }
        return *this;
    }

    template <JsonExtractable T>
    json_document_writer::array_proxy& json_document_writer::array_proxy::push_back(T&& value) noexcept {
        if (!doc_ || !arr_) return *this;

        yyjson_mut_val* val_node = nullptr;
        using DecayedT = std::decay_t<T>;

        if constexpr (std::same_as<DecayedT, bool>) {
            val_node = yyjson_mut_bool(doc_, value);
        } else if constexpr (std::is_signed_v<DecayedT> && std::integral<DecayedT>) {
            val_node = yyjson_mut_sint(doc_, static_cast<int64_t>(value));
        } else if constexpr (std::is_unsigned_v<DecayedT> && std::integral<DecayedT>) {
            val_node = yyjson_mut_uint(doc_, static_cast<uint64_t>(value));
        } else if constexpr (std::floating_point<DecayedT>) {
            val_node = yyjson_mut_real(doc_, static_cast<double>(value));
        } else if constexpr (std::convertible_to<T, std::string_view>) {
            std::string_view sv{value};
            val_node = yyjson_mut_strn(doc_, sv.data(), sv.size());
        }

        if (val_node) {
            yyjson_mut_arr_append(arr_, val_node);
        }
        return *this;
    }

    template <JsonExtractable T>
    json_document_writer::array_proxy& json_document_writer::array_proxy::push_back_copy(T&& value) noexcept {
        if (!doc_ || !arr_) return *this;

        yyjson_mut_val* val_node = nullptr;

        if constexpr (std::convertible_to<T, std::string_view>) {
            std::string_view sv{value};
            val_node = yyjson_mut_strncpy(doc_, sv.data(), sv.size());
        } else {
            return push_back(std::forward<T>(value));
        }

        if (val_node) {
            yyjson_mut_arr_append(arr_, val_node);
        }
        return *this;
    }

    inline yyjson_mut_val* json_document_writer::create_node_from_builder(yyjson_mut_doc* doc, const json_value_builder& builder) noexcept {
        return std::visit([doc](auto&& arg) -> yyjson_mut_val* {
            using T = std::decay_t<decltype(arg)>;

            if constexpr (std::is_same_v<T, std::nullptr_t>) {
                return yyjson_mut_null(doc);
            } else if constexpr (std::is_same_v<T, bool>) {
                return yyjson_mut_bool(doc, arg);
            } else if constexpr (std::is_same_v<T, int64_t>) {
                return yyjson_mut_sint(doc, arg);
            } else if constexpr (std::is_same_v<T, uint64_t>) {
                return yyjson_mut_uint(doc, arg);
            } else if constexpr (std::is_same_v<T, double>) {
                return yyjson_mut_real(doc, arg);
            } else if constexpr (std::is_same_v<T, std::string_view>) {
                return yyjson_mut_strncpy(doc, arg.data(), arg.size());
            } else if constexpr (std::is_same_v<T, json_value_builder::object_type>) {
                yyjson_mut_val* obj = yyjson_mut_obj(doc);
                for (const auto& pair : arg) {
                    yyjson_mut_val* key_node = yyjson_mut_strncpy(doc, pair.first.data(), pair.first.size());
                    yyjson_mut_val* val_node = create_node_from_builder(doc, pair.second);
                    yyjson_mut_obj_add(obj, key_node, val_node);
                }
                return obj;
            } else if constexpr (std::is_same_v<T, json_value_builder::array_type>) {
                yyjson_mut_val* arr = yyjson_mut_arr(doc);
                for (const auto& elem : arg) {
                    yyjson_mut_arr_append(arr, create_node_from_builder(doc, elem));
                }
                return arr;
            }
            return yyjson_mut_null(doc);
        }, builder.value);
    }

    // ######## SCHEMA MAPPING: member entry points ########

    template <typename T>
    Expected<T, json_load_error> json_value::load() const {
        return json_load<T>(*this);
    }

    template <typename T>
    Expected<T, json_load_error> json_document::load() const {
        return json_load<T>(root());
    }

    template <JsonMappable T>
    void json_document_writer::key_proxy::operator=(const T& value) && {
        object_proxy{doc_, root_}.set(key_, value);
    }

    template <JsonMappable T>
    json_document_writer::object_proxy& json_document_writer::object_proxy::set(std::string_view key, const T& value) {
        if (!doc_ || !obj_) return *this;
        yyjson_mut_val* val_node = detail::json_encode(doc_, value);
        if (val_node) yyjson_mut_obj_add(obj_, yyjson_mut_strn(doc_, key.data(), key.size()), val_node);
        return *this;
    }

    template <JsonMappable T>
    json_document_writer::array_proxy& json_document_writer::array_proxy::push_back(const T& value) {
        if (!doc_ || !arr_) return *this;
        yyjson_mut_val* val_node = detail::json_encode(doc_, value);
        if (val_node) yyjson_mut_arr_append(arr_, val_node);
        return *this;
    }

    // On allocation failure the writer is left with its empty default root.
    template <JsonMappable T>
    json_document_writer json_document_writer::from(const T& value) {
        json_document_writer w;
        if (w.doc_) {
            if (yyjson_mut_val* node = detail::json_encode(w.doc_.get(), value)) {
                w.root_ = node;
                yyjson_mut_doc_set_root(w.doc_.get(), node);
            }
        }
        return w;
    }
}

#endif /* CDY_JSON_IMPL_DEFINED */