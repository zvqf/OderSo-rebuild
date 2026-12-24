#pragma once
// Subset of nlohmann::json 3.x (used by the DLL): same types, same key order (std::map).
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>
#include <cstdint>
class Json {
public:
    using Object = std::map<std::string, Json>;
    using Array = std::vector<Json>;
    Json() = default;
    Json(std::nullptr_t) {}
    Json(bool v) : data(v) {}
    Json(int v) : data(static_cast<std::int64_t>(v)) {}
    Json(std::int64_t v) : data(v) {}
    Json(float v) : data(static_cast<double>(v)) {}
    Json(double v) : data(v) {}
    Json(const char* v) : data(std::string(v)) {}
    Json(std::string v) : data(std::move(v)) {}
    Json(Array v) : data(std::make_shared<Array>(std::move(v))) {}
    Json(Object v) : data(std::make_shared<Object>(std::move(v))) {}

    bool isNull() const { return std::holds_alternative<std::monostate>(data); }
    bool isObject() const { return std::holds_alternative<std::shared_ptr<Object>>(data); }
    bool isArray() const { return std::holds_alternative<std::shared_ptr<Array>>(data); }
    bool isString() const { return std::holds_alternative<std::string>(data); }
    bool contains(const std::string& key) const { return isObject() && object().count(key) != 0; }
    void erase(const std::string& key) { if (isObject()) object().erase(key); }
    const Json& at(const std::string& key) const;      // throws std::out_of_range
    Json& operator[](const std::string& key);          // null becomes an object
    Object& object() { return *std::get<std::shared_ptr<Object>>(data); }
    const Object& object() const { return *std::get<std::shared_ptr<Object>>(data); }
    Array& array() { return *std::get<std::shared_ptr<Array>>(data); }
    const Array& array() const { return *std::get<std::shared_ptr<Array>>(data); }
    void push_back(Json v);

    // Conversions: an unexpected type throws std::runtime_error, like type_error in the DLL.
    template <class N> N number() const {
        if (auto b = std::get_if<bool>(&data)) return static_cast<N>(*b);
        if (auto i = std::get_if<std::int64_t>(&data)) return static_cast<N>(*i);
        if (auto d = std::get_if<double>(&data)) return static_cast<N>(*d);
        typeError("number");
    }
    bool boolean() const;
    const std::string& string() const;

    std::string dump(int indent = -1) const;
    static std::optional<Json> parse(std::string_view text);
private:
    [[noreturn]] void typeError(const char* expected) const;
    void write(std::string& out, int indent, int depth) const;
    std::variant<std::monostate, bool, std::int64_t, double, std::string, std::shared_ptr<Array>, std::shared_ptr<Object>> data;
};
