// CConfig (samp.dll 0x10065490–0x10065C70): sa-mp.cfg, lines of "name=value" where the value is an int, a "string" or
// a float. Names are lowercased. Every write saves the whole file right away.
#include "CConfig.h"
#include "Hook.h"
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
constexpr int kEntries = 0x200, kEntrySize = 0x3D;
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
inline uint8_t* Entry(CConfig* c, int i) { return reinterpret_cast<uint8_t*>(c) + i * kEntrySize; }
inline int& Used(CConfig* c, int i) { return F<int>(c, 0x7A00 + i * 4); }
inline int& Count(CConfig* c) { return F<int>(c, 0x8305); }
inline char* Path(CConfig* c) { return &F<char>(c, 0x8200); }
// String values are allocated and freed with samp.dll's CRT (the original code frees them too).
inline void* SampCalloc(size_t n, size_t s) { return samp::Cdecl<void*>(0x100C71BA, n, s); }
inline void SampFree(void* p) { samp::Cdecl<void>(0x100C7275, p); }
// samp.dll's _strlwr in the "C" locale: only touches uppercase Latin letters. We write the same way because callers
// pass string literals (read-only memory), and UCRT's _strlwr may rewrite every character.
inline void LowerInPlace(char* s) {
    for (; *s; ++s)
        if (*s >= 'A' && *s <= 'Z') *s = static_cast<char>(*s + ('a' - 'A'));
}
}

// 0x10065490: free the string values and mark every entry as unused.
void CConfig::FreeAll() {
    for (int i = 0; i < kEntries; ++i) {
        if (Used(this, i) && F<char*>(Entry(this, i), 0x39)) SampFree(F<char*>(Entry(this, i), 0x39));
        Used(this, i) = 0;
    }
}
// 0x100654D0: number of entries = index of the last used one + 1 (1 if there are none, same as in the original).
void CConfig::RecalcCount() {
    int last = 0;
    for (int i = 0; i < kEntries; ++i)
        if (Used(this, i)) last = i;
    Count(this) = last + 1;
}
// 0x10065520
int CConfig::FindEntry(char* name) {
    LowerInPlace(name);
    for (int i = 0; i < Count(this); ++i)
        if (Used(this, i) && !std::strcmp(name, reinterpret_cast<char*>(Entry(this, i)))) return i;
    return -1;
}
// 0x100655C0
bool CConfig::IsValueSet(char* name) { return FindEntry(name) >= 0; }
// 0x100655E0: takes the first free entry for a name (up to 0x28 characters).
int CConfig::AddEntry(char* name) {
    int i = 0;
    while (i < kEntries && Used(this, i)) ++i;
    if (i == kEntries) return -1;
    if (std::strlen(name) > 0x28) return -1;
    LowerInPlace(name);
    uint8_t* e = Entry(this, i);
    std::strcpy(reinterpret_cast<char*>(e), name);
    F<int>(e, 0x29) = 0;
    F<int>(e, 0x2D) = 0;
    Used(this, i) = 1;
    RecalcCount();
    return i;
}
// 0x100656A0 / 0x100656D0 / 0x10065700: value of the requested type (otherwise 0 / nullptr / 0.0).
int CConfig::GetIntValue(const char* name) {
    int i = FindEntry(const_cast<char*>(name));
    if (i < 0 || F<int>(Entry(this, i), 0x2D) != 1) return 0;
    return F<int>(Entry(this, i), 0x31);
}
char* CConfig::GetStringValue(const char* name) {
    int i = FindEntry(const_cast<char*>(name));
    if (i < 0 || F<int>(Entry(this, i), 0x2D) != 2) return nullptr;
    return F<char*>(Entry(this, i), 0x39);
}
float CConfig::GetFloatValue(const char* name) {
    int i = FindEntry(const_cast<char*>(name));
    if (i < 0 || F<int>(Entry(this, i), 0x2D) != 3) return 0.0f;
    return F<float>(Entry(this, i), 0x35);
}
// 0x10065730
int CConfig::RemoveEntry(char* name) {
    int i = FindEntry(name);
    if (i < 0) return 0;
    uint8_t* e = Entry(this, i);
    if (F<char*>(e, 0x39)) SampFree(F<char*>(e, 0x39));
    std::memset(e, 0, kEntrySize);
    Used(this, i) = 0;
    RecalcCount();
    return 1;
}
// 0x10065790
int CConfig::GetValueType(char* name) {
    int i = FindEntry(name);
    return i < 0 ? 0 : F<int>(Entry(this, i), 0x2D);
}
// 0x100657C0
uint8_t* CConfig::GetEntry(int index) {
    if (index < 0 || index >= kEntries || !Used(this, index)) return nullptr;
    return Entry(this, index);
}
// 0x100657F0: "in quotes" is a string (2), with a dot it's a float (3), otherwise an int (1); empty gives 0.
int CConfig::DetectValueType(const char* v) {
    if (!v || !std::strlen(v)) return 0;
    if (v[0] == '"' && v[std::strlen(v) - 1] == '"') return 2;
    return std::strchr(v, '.') ? 3 : 1;
}
// 0x10065860: write all values to the file.
int CConfig::Save() {
    FILE* f = std::fopen(Path(this), "w");
    if (!f) return 0;
    for (int i = 0; i < kEntries; ++i) {
        if (!Used(this, i)) continue;
        uint8_t* e = Entry(this, i);
        const char* name = reinterpret_cast<const char*>(e);
        switch (F<int>(e, 0x2D)) {
        case 1: std::fprintf(f, "%s=%d\n", name, F<int>(e, 0x31)); break;
        case 2:
            if (F<char*>(e, 0x39)) std::fprintf(f, "%s=\"%s\"\n", name, F<char*>(e, 0x39));
            break;
        case 3: std::fprintf(f, "%s=%f\n", name, static_cast<double>(F<float>(e, 0x35))); break;
        default: break;
        }
    }
    std::fclose(f);
    return 1;
}
// Finds or creates the entry for a value. Without rw, only entries not marked rw can be changed.
static uint8_t* EntryForWrite(CConfig* c, const char* name, int rw) {
    int i = c->FindEntry(const_cast<char*>(name));
    if (i < 0 && (i = c->AddEntry(const_cast<char*>(name))) < 0) return nullptr;
    uint8_t* e = Entry(c, i);
    if (rw) F<int>(e, 0x29) = 1;
    else if (F<int>(e, 0x29)) return nullptr;
    return e;
}
// 0x10065910 / 0x10065970 / 0x10065A10
int CConfig::SetIntValue(const char* name, int v, int rw) {
    uint8_t* e = EntryForWrite(this, name, rw);
    if (!e) return 0;
    F<int>(e, 0x31) = v;
    F<int>(e, 0x2D) = 1;
    Save();
    return 1;
}
int CConfig::SetStringValue(const char* name, const char* v, int rw) {
    uint8_t* e = EntryForWrite(this, name, rw);
    if (!e) return 0;
    F<int>(e, 0x2D) = 2;
    if (F<char*>(e, 0x39)) SampFree(F<char*>(e, 0x39));
    char* s = static_cast<char*>(SampCalloc(1, std::strlen(v) + 1));
    F<char*>(e, 0x39) = s;
    std::strcpy(s, v);
    Save();
    return 1;
}
int CConfig::SetFloatValue(const char* name, float v, int rw) {
    uint8_t* e = EntryForWrite(this, name, rw);
    if (!e) return 0;
    F<float>(e, 0x35) = v;
    F<int>(e, 0x2D) = 3;
    Save();
    return 1;
}
// 0x10065A70: sets a value from the file, guessing its type from how it looks (quotes are stripped in place).
int CConfig::ParseValue(const char* name, char* value) {
    switch (DetectValueType(value)) {
    case 1: return SetIntValue(name, std::atoi(value), 0);
    case 2: {
        size_t n = std::strlen(value);
        std::strncpy(value, value + 1, n - 1);
        value[n - 2] = 0;
        return SetStringValue(name, value, 0);
    }
    case 3: return SetFloatValue(name, static_cast<float>(std::atof(value)), 0);
    default: return 0;
    }
}
// 0x10065B00: parses the file: "name = value"; ';' and '[' start comments/sections; names are lowercased.
int CConfig::Load() {
    FILE* f = std::fopen(Path(this), "r");
    if (!f) return 0;
    char line[0x104], key[0x104], val[0x104];
    while (!std::feof(f)) {
        std::fgets(line, 0x100, f);
        const char* s = line;
        while (*s == ' ' || *s == '\t') ++s;
        if (!*s || *s == ';' || *s == '\n' || *s == '[') continue;
        int k = 0;
        while (*s && *s != ' ' && *s != '=' && *s != '\n' && *s != '\t' && *s != ';')
            key[k++] = static_cast<char>(std::tolower(static_cast<unsigned char>(*s++)));
        if (!k) continue;
        key[k] = 0;
        while (*s == ' ' || *s == '\t') ++s;
        if (*s != '=') continue;
        ++s;
        while (*s == ' ' || *s == '\t') ++s;
        if (!*s) continue;
        int v = 0;
        while (*s && *s != '\n') val[v++] = *s++;
        if (!v) continue;
        val[v] = 0;
        for (char* p = val + v - 1; *p == ' ' || *p == '\t' || *p == '\r'; --p) *p = 0;
        ParseValue(key, val);
    }
    std::fclose(f);
    return 1;
}
// 0x10065C70: ctor(path): empty entries; loads the file if a path is given.
CConfig* CConfig::Construct(const char* path) {
    for (int i = 0; i < kEntries; ++i) {
        std::memset(Entry(this, i), 0, kEntrySize);
        Used(this, i) = 0;
    }
    Count(this) = 0;
    if (path && std::strlen(path)) {
        std::strcpy(Path(this), path);
        Load();
    }
    return this;
}

void InjectConfigHooks() {
    RH_METHOD("CConfig::FreeAll",         0x10065490, &CConfig::FreeAll);
    RH_METHOD("CConfig::RecalcCount",     0x100654D0, &CConfig::RecalcCount);
    RH_METHOD("CConfig::FindEntry",       0x10065520, &CConfig::FindEntry);
    RH_METHOD("CConfig::IsValueSet",      0x100655C0, &CConfig::IsValueSet);
    RH_METHOD("CConfig::AddEntry",        0x100655E0, &CConfig::AddEntry);
    RH_METHOD("CConfig::GetIntValue",     0x100656A0, &CConfig::GetIntValue);
    RH_METHOD("CConfig::GetStringValue",  0x100656D0, &CConfig::GetStringValue);
    RH_METHOD("CConfig::GetFloatValue",   0x10065700, &CConfig::GetFloatValue);
    RH_METHOD("CConfig::RemoveEntry",     0x10065730, &CConfig::RemoveEntry);
    RH_METHOD("CConfig::GetValueType",    0x10065790, &CConfig::GetValueType);
    RH_METHOD("CConfig::GetEntry",        0x100657C0, &CConfig::GetEntry);
    RH_METHOD("CConfig::DetectValueType", 0x100657F0, &CConfig::DetectValueType);
    RH_METHOD("CConfig::Save",            0x10065860, &CConfig::Save);
    RH_METHOD("CConfig::SetIntValue",     0x10065910, &CConfig::SetIntValue);
    RH_METHOD("CConfig::SetStringValue",  0x10065970, &CConfig::SetStringValue);
    RH_METHOD("CConfig::SetFloatValue",   0x10065A10, &CConfig::SetFloatValue);
    RH_METHOD("CConfig::ParseValue",      0x10065A70, &CConfig::ParseValue);
    RH_METHOD("CConfig::Load",            0x10065B00, &CConfig::Load);
    RH_METHOD("CConfig::CConfig",         0x10065C70, &CConfig::Construct);
}
