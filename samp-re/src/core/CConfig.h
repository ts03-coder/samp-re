#pragma once
#include "Base.h"

// CConfig: sa-mp.cfg. The only instance is samp::pConfig() (0x1026E8C4). Implemented in core/CConfig.cpp.

enum ConfigValueType : int {
    CONFIG_VALUE_NONE   = 0,
    CONFIG_VALUE_INT    = 1,
    CONFIG_VALUE_STRING = 2,
    CONFIG_VALUE_FLOAT  = 3,
};

#pragma pack(push, 1)
struct ConfigEntry {
    char            name[41];      // +0x00 lowercase, up to 40 characters
    int             readOnly;      // +0x29 only a call with rw != 0 may change the value
    ConfigValueType type;          // +0x2D
    int             intValue;      // +0x31
    float           floatValue;    // +0x35
    char*           stringValue;   // +0x39 allocated with samp.dll's CRT
};
VALIDATE_SIZE(ConfigEntry, 0x3D);

class CConfig {
public:
    static constexpr int MAX_ENTRIES = 512;
    static constexpr int MAX_NAME_LENGTH = 40;

    ConfigEntry m_entries[MAX_ENTRIES];   // +0x0000
    int         m_used[MAX_ENTRIES];      // +0x7A00
    char        m_path[261];              // +0x8200
    int         m_count;                  // +0x8305 index of the last used entry + 1

    CConfig* Construct(const char* path) { return samp::Thiscall<CConfig*>(0x10065C70, this, path); }
    void     FreeAll();                                         // 0x10065490
    void     RecalcCount();                                     // 0x100654D0
    int      FindEntry(char* name);                             // 0x10065520 (lowercases the name in place)
    bool IsValueSet(const char* name) { return samp::Thiscall<bool>(0x100655C0, this, name); }
    int      AddEntry(char* name);                              // 0x100655E0
    int      GetIntValue(const char* name);                     // 0x100656A0
    char* GetStringValue(const char* name) { return samp::Thiscall<char*>(0x100656D0, this, name); }
    float    GetFloatValue(const char* name);                   // 0x10065700
    int      RemoveEntry(char* name);                           // 0x10065730
    int      GetValueType(char* name);                          // 0x10065790
    ConfigEntry* GetEntry(int index);                           // 0x100657C0
    int      DetectValueType(const char* value);                // 0x100657F0
    int      Save();                                            // 0x10065860
    int      SetIntValue(const char* name, int v, int rw);      // 0x10065910
    int      SetStringValue(const char* name, const char* v, int rw);   // 0x10065970
    int      SetFloatValue(const char* name, float v, int rw);  // 0x10065A10
    int      ParseValue(const char* name, char* value);         // 0x10065A70
    int      Load();                                            // 0x10065B00

    // Implementations of the methods above that are called through their original addresses.
    bool IsValueSetImpl(const char* name);
    char* GetStringValueImpl(const char* name);
    CConfig* ConstructImpl(const char* path);
};
#pragma pack(pop)
VALIDATE_OFFSET(CConfig, m_used, 0x7A00);
VALIDATE_OFFSET(CConfig, m_path, 0x8200);
VALIDATE_OFFSET(CConfig, m_count, 0x8305);
VALIDATE_SIZE(CConfig, 0x8309);
