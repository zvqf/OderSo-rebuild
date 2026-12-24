#include "Json.h"
#include <charconv>
#include <cmath>
#include <stdexcept>
void Json::typeError(const char* expected) const { throw std::runtime_error(std::string("type must be ") + expected); }
bool Json::boolean() const { if (auto b = std::get_if<bool>(&data)) return *b; typeError("boolean"); }
const std::string& Json::string() const { if (auto s = std::get_if<std::string>(&data)) return *s; typeError("string"); }
const Json& Json::at(const std::string& key) const {
    if (!isObject()) typeError("object");
    return object().at(key);
}
Json& Json::operator[](const std::string& key) {
    if (isNull()) data = std::make_shared<Object>();
    if (!isObject()) typeError("object");
    return object()[key];
}
void Json::push_back(Json v) {
    if (isNull()) data = std::make_shared<Array>();
    if (!isArray()) typeError("array");
    array().push_back(std::move(v));
}
static void quote(std::string& o, const std::string& s) {
    o += '"';
    for (unsigned char c : s) switch (c) {
        case '"': o += "\\\""; break;
        case '\\': o += "\\\\"; break;
        case '\b': o += "\\b"; break;
        case '\f': o += "\\f"; break;
        case '\n': o += "\\n"; break;
        case '\r': o += "\\r"; break;
        case '\t': o += "\\t"; break;
        default:
            if (c < 0x20) { static const char h[] = "0123456789abcdef"; o += "\\u00"; o += h[c >> 4]; o += h[c & 15]; }
            else o += static_cast<char>(c);
    }
    o += '"';
}
void Json::write(std::string& o, int indent, int depth) const {
    auto line = [&](int d) { if (indent >= 0) { o += '\n'; o.append(static_cast<std::size_t>(indent) * d, ' '); } };
    if (isNull()) o += "null";
    else if (auto b = std::get_if<bool>(&data)) o += *b ? "true" : "false";
    else if (auto i = std::get_if<std::int64_t>(&data)) o += std::to_string(*i);
    else if (auto d = std::get_if<double>(&data)) {
        if (!std::isfinite(*d)) { o += "null"; return; }
        char buf[32]; const auto r = std::to_chars(buf, buf + sizeof buf, *d); std::string t(buf, r.ptr);
        if (t.find_first_of(".e") == std::string::npos) t += ".0";
        o += t;
    } else if (auto s = std::get_if<std::string>(&data)) quote(o, *s);
    else if (isArray()) {
        if (array().empty()) { o += "[]"; return; }
        o += '['; bool first = true;
        for (const Json& v : array()) { if (!first) o += ','; first = false; line(depth + 1); v.write(o, indent, depth + 1); }
        line(depth); o += ']';
    } else {
        if (object().empty()) { o += "{}"; return; }
        o += '{'; bool first = true;
        for (const auto& [k, v] : object()) { if (!first) o += ','; first = false; line(depth + 1); quote(o, k); o += indent >= 0 ? ": " : ":"; v.write(o, indent, depth + 1); }
        line(depth); o += '}';
    }
}
std::string Json::dump(int indent) const { std::string o; write(o, indent, 0); return o; }

namespace {
struct Parser {
    std::string_view t; std::size_t i = 0;
    struct Bad {};
    char peek() { while (i < t.size() && (t[i] == ' ' || t[i] == '\n' || t[i] == '\r' || t[i] == '\t')) ++i; if (i >= t.size()) throw Bad{}; return t[i]; }
    void need(char c) { if (peek() != c) throw Bad{}; ++i; }
    bool word(std::string_view w) { if (t.substr(i, w.size()) != w) return false; i += w.size(); return true; }
    unsigned hex4() { unsigned v = 0; if (i + 4 > t.size()) throw Bad{}; const auto r = std::from_chars(t.data() + i, t.data() + i + 4, v, 16); if (r.ptr != t.data() + i + 4) throw Bad{}; i += 4; return v; }
    static void utf8(std::string& o, unsigned c) {
        if (c < 0x80) o += static_cast<char>(c);
        else if (c < 0x800) { o += static_cast<char>(0xC0 | c >> 6); o += static_cast<char>(0x80 | (c & 63)); }
        else if (c < 0x10000) { o += static_cast<char>(0xE0 | c >> 12); o += static_cast<char>(0x80 | (c >> 6 & 63)); o += static_cast<char>(0x80 | (c & 63)); }
        else { o += static_cast<char>(0xF0 | c >> 18); o += static_cast<char>(0x80 | (c >> 12 & 63)); o += static_cast<char>(0x80 | (c >> 6 & 63)); o += static_cast<char>(0x80 | (c & 63)); }
    }
    std::string str() {
        need('"'); std::string o;
        for (;;) {
            if (i >= t.size()) throw Bad{};
            const char c = t[i++];
            if (c == '"') return o;
            if (static_cast<unsigned char>(c) < 0x20) throw Bad{};
            if (c != '\\') { o += c; continue; }
            if (i >= t.size()) throw Bad{};
            switch (t[i++]) {
                case '"': o += '"'; break; case '\\': o += '\\'; break; case '/': o += '/'; break;
                case 'b': o += '\b'; break; case 'f': o += '\f'; break; case 'n': o += '\n'; break; case 'r': o += '\r'; break; case 't': o += '\t'; break;
                case 'u': { unsigned c1 = hex4(); if (c1 >= 0xD800 && c1 < 0xDC00) { if (!word("\\u")) throw Bad{}; const unsigned c2 = hex4(); if (c2 < 0xDC00 || c2 > 0xDFFF) throw Bad{}; c1 = 0x10000 + ((c1 - 0xD800) << 10) + (c2 - 0xDC00); } utf8(o, c1); break; }
                default: throw Bad{};
            }
        }
    }
    Json value(int depth) {
        if (depth > 256) throw Bad{};
        const char c = peek();
        if (c == '{') {
            ++i; Json::Object o;
            if (peek() == '}') { ++i; return o; }
            for (;;) { peek(); std::string k = str(); need(':'); o[k] = value(depth + 1); if (peek() == ',') { ++i; continue; } need('}'); return o; }
        }
        if (c == '[') {
            ++i; Json::Array a;
            if (peek() == ']') { ++i; return a; }
            for (;;) { a.push_back(value(depth + 1)); if (peek() == ',') { ++i; continue; } need(']'); return a; }
        }
        if (c == '"') return str();
        if (word("true")) return true;
        if (word("false")) return false;
        if (word("null")) return nullptr;
        std::size_t e = i; bool real = false;
        while (e < t.size() && (std::string_view("+-.eE").find(t[e]) != std::string_view::npos || (t[e] >= '0' && t[e] <= '9'))) { real |= t[e] == '.' || t[e] == 'e' || t[e] == 'E'; ++e; }
        const char *b = t.data() + i, *q = t.data() + e;
        if (!real) { std::int64_t v; const auto r = std::from_chars(b, q, v); if (r.ec == std::errc{} && r.ptr == q) { i = e; return v; } }
        double d; const auto r = std::from_chars(b, q, d);
        if (r.ec != std::errc{} || r.ptr != q) throw Bad{};
        i = e; return d;
    }
};
}
std::optional<Json> Json::parse(std::string_view text) {
    Parser p{text};
    try {
        Json v = p.value(0);
        while (p.i < text.size() && std::string_view(" \n\r\t").find(text[p.i]) != std::string_view::npos) ++p.i;
        if (p.i != text.size()) return std::nullopt;
        return v;
    } catch (const Parser::Bad&) { return std::nullopt; }
}
