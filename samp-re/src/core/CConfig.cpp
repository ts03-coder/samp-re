// CConfig (samp.dll 0x10065490–0x10065C70): sa-mp.cfg, lines of "name=value" where the value is an int, a "string" or
// a float. Names are lowercased. Every write saves the whole file right away.
#include "CConfig.h"
#include "Hook.h"
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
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
    for (int i = 0; i < MAX_ENTRIES; ++i) {
        if (m_used[i] && m_entries[i].stringValue) SampFree(m_entries[i].stringValue);
        m_used[i] = 0;
    }
}
// 0x100654D0: number of entries = index of the last used one + 1 (1 if there are none, same as in the original).
void CConfig::RecalcCount() {
    int last = 0;
    for (int i = 0; i < MAX_ENTRIES; ++i)
        if (m_used[i]) last = i;
    m_count = last + 1;
}
// 0x10065520
int CConfig::FindEntry(char* name) {
    LowerInPlace(name);
    for (int i = 0; i < m_count; ++i)
        if (m_used[i] && !std::strcmp(name, m_entries[i].name)) return i;
    return -1;
}
// 0x100655C0
bool CConfig::IsValueSet(char* name) { return FindEntry(name) >= 0; }
// 0x100655E0: takes the first free entry for a name.
int CConfig::AddEntry(char* name) {
    int i = 0;
    while (i < MAX_ENTRIES && m_used[i]) ++i;
    if (i == MAX_ENTRIES) return -1;
    if (std::strlen(name) > MAX_NAME_LENGTH) return -1;
    LowerInPlace(name);
    ConfigEntry& entry = m_entries[i];
    std::strcpy(entry.name, name);
    entry.readOnly = 0;
    entry.type = CONFIG_VALUE_NONE;
    m_used[i] = 1;
    RecalcCount();
    return i;
}
// 0x100656A0 / 0x100656D0 / 0x10065700: value of the requested type (otherwise 0 / nullptr / 0.0).
int CConfig::GetIntValue(const char* name) {
    int i = FindEntry(const_cast<char*>(name));
    if (i < 0 || m_entries[i].type != CONFIG_VALUE_INT) return 0;
    return m_entries[i].intValue;
}
char* CConfig::GetStringValue(const char* name) {
    int i = FindEntry(const_cast<char*>(name));
    if (i < 0 || m_entries[i].type != CONFIG_VALUE_STRING) return nullptr;
    return m_entries[i].stringValue;
}
float CConfig::GetFloatValue(const char* name) {
    int i = FindEntry(const_cast<char*>(name));
    if (i < 0 || m_entries[i].type != CONFIG_VALUE_FLOAT) return 0.0f;
    return m_entries[i].floatValue;
}
// 0x10065730
int CConfig::RemoveEntry(char* name) {
    int i = FindEntry(name);
    if (i < 0) return 0;
    if (m_entries[i].stringValue) SampFree(m_entries[i].stringValue);
    std::memset(&m_entries[i], 0, sizeof(ConfigEntry));
    m_used[i] = 0;
    RecalcCount();
    return 1;
}
// 0x10065790
int CConfig::GetValueType(char* name) {
    int i = FindEntry(name);
    return i < 0 ? CONFIG_VALUE_NONE : m_entries[i].type;
}
// 0x100657C0
ConfigEntry* CConfig::GetEntry(int index) {
    if (index < 0 || index >= MAX_ENTRIES || !m_used[index]) return nullptr;
    return &m_entries[index];
}
// 0x100657F0: "in quotes" is a string, with a dot it's a float, otherwise an int.
int CConfig::DetectValueType(const char* v) {
    if (!v || !std::strlen(v)) return CONFIG_VALUE_NONE;
    if (v[0] == '"' && v[std::strlen(v) - 1] == '"') return CONFIG_VALUE_STRING;
    return std::strchr(v, '.') ? CONFIG_VALUE_FLOAT : CONFIG_VALUE_INT;
}
// 0x10065860: write all values to the file.
int CConfig::Save() {
    FILE* f = std::fopen(m_path, "w");
    if (!f) return 0;
    for (int i = 0; i < MAX_ENTRIES; ++i) {
        if (!m_used[i]) continue;
        const ConfigEntry& entry = m_entries[i];
        switch (entry.type) {
        case CONFIG_VALUE_INT: std::fprintf(f, "%s=%d\n", entry.name, entry.intValue); break;
        case CONFIG_VALUE_STRING:
            if (entry.stringValue) std::fprintf(f, "%s=\"%s\"\n", entry.name, entry.stringValue);
            break;
        case CONFIG_VALUE_FLOAT: std::fprintf(f, "%s=%f\n", entry.name, static_cast<double>(entry.floatValue)); break;
        default: break;
        }
    }
    std::fclose(f);
    return 1;
}
// Finds or creates the entry for a value. rw marks the entry read-only, and after that only calls with rw can change it.
static ConfigEntry* EntryForWrite(CConfig* c, const char* name, int rw) {
    int i = c->FindEntry(const_cast<char*>(name));
    if (i < 0 && (i = c->AddEntry(const_cast<char*>(name))) < 0) return nullptr;
    ConfigEntry* entry = &c->m_entries[i];
    if (rw) entry->readOnly = 1;
    else if (entry->readOnly) return nullptr;
    return entry;
}
// 0x10065910 / 0x10065970 / 0x10065A10
int CConfig::SetIntValue(const char* name, int v, int rw) {
    ConfigEntry* entry = EntryForWrite(this, name, rw);
    if (!entry) return 0;
    entry->intValue = v;
    entry->type = CONFIG_VALUE_INT;
    Save();
    return 1;
}
int CConfig::SetStringValue(const char* name, const char* v, int rw) {
    ConfigEntry* entry = EntryForWrite(this, name, rw);
    if (!entry) return 0;
    entry->type = CONFIG_VALUE_STRING;
    if (entry->stringValue) SampFree(entry->stringValue);
    entry->stringValue = static_cast<char*>(SampCalloc(1, std::strlen(v) + 1));
    std::strcpy(entry->stringValue, v);
    Save();
    return 1;
}
int CConfig::SetFloatValue(const char* name, float v, int rw) {
    ConfigEntry* entry = EntryForWrite(this, name, rw);
    if (!entry) return 0;
    entry->floatValue = v;
    entry->type = CONFIG_VALUE_FLOAT;
    Save();
    return 1;
}
// 0x10065A70: sets a value from the file, guessing its type from how it looks (quotes are stripped in place).
int CConfig::ParseValue(const char* name, char* value) {
    switch (DetectValueType(value)) {
    case CONFIG_VALUE_INT: return SetIntValue(name, std::atoi(value), 0);
    case CONFIG_VALUE_STRING: {
        size_t n = std::strlen(value);
        std::strncpy(value, value + 1, n - 1);
        value[n - 2] = 0;
        return SetStringValue(name, value, 0);
    }
    case CONFIG_VALUE_FLOAT: return SetFloatValue(name, static_cast<float>(std::atof(value)), 0);
    default: return 0;
    }
}
// 0x10065B00: parses the file: "name = value"; ';' and '[' start comments/sections; names are lowercased.
int CConfig::Load() {
    FILE* f = std::fopen(m_path, "r");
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
    for (int i = 0; i < MAX_ENTRIES; ++i) {
        std::memset(&m_entries[i], 0, sizeof(ConfigEntry));
        m_used[i] = 0;
    }
    m_count = 0;
    if (path && std::strlen(path)) {
        std::strcpy(m_path, path);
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
