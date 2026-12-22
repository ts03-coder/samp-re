// Minimal JSON: just what MCP needs. Strings are UTF-8.
#pragma once
#include <charconv>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

class Json {
public:
    enum Type { Null, Bool, Number, String, Array, Object };
    using Member = std::pair<std::string, Json>;

    Json() = default;
    Json(bool v) : type(Bool), number(v) {}
    Json(int v) : type(Number), number(v) {}
    Json(uint32_t v) : type(Number), number(v) {}
    Json(double v) : type(Number), number(v) {}
    Json(const char* v) : type(String), text(v) {}
    Json(std::string v) : type(String), text(std::move(v)) {}
    static Json MakeArray() { Json j; j.type = Array; return j; }
    static Json MakeObject(std::initializer_list<Member> m = {}) { Json j; j.type = Object; j.members = m; return j; }

    Type type = Null;
    double number = 0;
    std::string text;
    std::vector<Json> items;
    std::vector<Member> members;

    const Json* Find(std::string_view key) const {
        for (auto& [k, v] : members) if (k == key) return &v;
        return nullptr;
    }
    Json& Set(std::string key, Json value) { members.emplace_back(std::move(key), std::move(value)); return *this; }
    void Push(Json value) { items.push_back(std::move(value)); }

    std::string Dump() const { std::string out; Write(out); return out; }
    static Json Parse(std::string_view s) {
        Parser p{s};
        Json j = p.Value(0);
        p.Space();
        if (p.at != s.size()) p.Fail("trailing data");
        return j;
    }

private:
    static void WriteString(std::string& out, const std::string& s) {
        out += '"';
        for (const char c : s) {
            if (c == '"' || c == '\\') { out += '\\'; out += c; }
            else if (c == '\n') out += "\\n";
            else if (static_cast<unsigned char>(c) < 0x20) { char b[8]; std::snprintf(b, sizeof b, "\\u%04x", c); out += b; }
            else out += c;
        }
        out += '"';
    }
    void Write(std::string& out) const {
        bool first = true;
        const auto comma = [&] { if (!first) out += ','; first = false; };
        switch (type) {
        case Null: out += "null"; break;
        case Bool: out += number != 0 ? "true" : "false"; break;
        case Number: {
            if (!std::isfinite(number)) { out += "null"; break; }
            char b[32];
            const auto r = std::to_chars(b, b + sizeof b, number);
            out.append(b, r.ptr);
            break;
        }
        case String: WriteString(out, text); break;
        case Array:
            out += '[';
            for (auto& v : items) { comma(); v.Write(out); }
            out += ']';
            break;
        case Object:
            out += '{';
            for (auto& [k, v] : members) { comma(); WriteString(out, k); out += ':'; v.Write(out); }
            out += '}';
            break;
        }
    }

    struct Parser {
        std::string_view s;
        size_t at = 0;

        [[noreturn]] void Fail(const char* what) const { throw std::runtime_error(std::string("JSON: ") + what); }
        void Space() { while (at < s.size() && (s[at] == ' ' || s[at] == '\t' || s[at] == '\n' || s[at] == '\r')) ++at; }
        bool Take(char c) { Space(); if (at < s.size() && s[at] == c) { ++at; return true; } return false; }
        bool Word(std::string_view w) { if (s.substr(at, w.size()) != w) return false; at += w.size(); return true; }

        Json Value(int depth) {
            if (depth > 32) Fail("too deep");
            Space();
            if (at >= s.size()) Fail("unexpected end");
            if (s[at] == '"') return Json(Str());
            if (Take('[')) {
                Json j = MakeArray();
                if (Take(']')) return j;
                do j.Push(Value(depth + 1)); while (Take(','));
                if (!Take(']')) Fail("expected ]");
                return j;
            }
            if (Take('{')) {
                Json j = MakeObject();
                if (Take('}')) return j;
                do {
                    Space();
                    if (at >= s.size() || s[at] != '"') Fail("expected key");
                    std::string key = Str();
                    if (!Take(':')) Fail("expected :");
                    j.Set(std::move(key), Value(depth + 1));
                } while (Take(','));
                if (!Take('}')) Fail("expected }");
                return j;
            }
            if (Word("true")) return Json(true);
            if (Word("false")) return Json(false);
            if (Word("null")) return Json();
            double v = 0;
            const auto r = std::from_chars(s.data() + at, s.data() + s.size(), v);
            if (r.ec != std::errc{}) Fail("bad value");
            at = static_cast<size_t>(r.ptr - s.data());
            return Json(v);
        }
        unsigned Hex4() {
            unsigned v = 0;
            if (at + 4 > s.size() || std::from_chars(s.data() + at, s.data() + at + 4, v, 16).ptr != s.data() + at + 4) Fail("bad \\u");
            at += 4;
            return v;
        }
        std::string Str() {
            std::string out;
            for (++at;;) {
                if (at >= s.size()) Fail("unterminated string");
                const char c = s[at++];
                if (c == '"') return out;
                if (c != '\\') { out += c; continue; }
                if (at >= s.size()) Fail("unterminated string");
                switch (const char e = s[at++]) {
                case 'n': out += '\n'; break;
                case 't': out += '\t'; break;
                case 'r': out += '\r'; break;
                case 'b': out += '\b'; break;
                case 'f': out += '\f'; break;
                case 'u': {
                    unsigned u = Hex4();
                    if (u >= 0xD800 && u < 0xDC00 && Word("\\u")) u = 0x10000 + ((u - 0xD800) << 10) + (Hex4() - 0xDC00);
                    if (u < 0x80) out += static_cast<char>(u);
                    else if (u < 0x800) { out += static_cast<char>(0xC0 | u >> 6); out += static_cast<char>(0x80 | (u & 63)); }
                    else if (u < 0x10000) { out += static_cast<char>(0xE0 | u >> 12); out += static_cast<char>(0x80 | (u >> 6 & 63)); out += static_cast<char>(0x80 | (u & 63)); }
                    else { out += static_cast<char>(0xF0 | u >> 18); out += static_cast<char>(0x80 | (u >> 12 & 63)); out += static_cast<char>(0x80 | (u >> 6 & 63)); out += static_cast<char>(0x80 | (u & 63)); }
                    break;
                }
                default: out += e;
                }
            }
        }
    };
};
