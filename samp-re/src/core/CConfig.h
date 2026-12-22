#pragma once
#include "Base.h"

// CConfig: sa-mp.cfg. Singleton samp::pConfig() (0x1026E8C4), size 0x8309. Implemented in core/CConfig.cpp.
// 512 entries of 0x3D bytes: +0x00 name (up to 0x28 characters, lowercase), +0x29 rw (writing allowed),
// +0x2D type (1 int, 2 string, 3 float), +0x31 int, +0x35 float, +0x39 string (calloc from samp's CRT).
// +0x7A00 which entries are used [512], +0x8200 file path, +0x8305 number of entries (last used + 1).
class CConfig {
public:
    CConfig* Construct(const char* path);                       // 0x10065C70
    void     FreeAll();                                         // 0x10065490
    void     RecalcCount();                                     // 0x100654D0
    int      FindEntry(char* name);                             // 0x10065520 (lowercases the name in place)
    bool     IsValueSet(char* name);                            // 0x100655C0
    int      AddEntry(char* name);                              // 0x100655E0
    int      GetIntValue(const char* name);                     // 0x100656A0
    char*    GetStringValue(const char* name);                  // 0x100656D0
    float    GetFloatValue(const char* name);                   // 0x10065700
    int      RemoveEntry(char* name);                           // 0x10065730
    int      GetValueType(char* name);                          // 0x10065790
    uint8_t* GetEntry(int index);                               // 0x100657C0
    int      DetectValueType(const char* value);                // 0x100657F0
    int      Save();                                            // 0x10065860
    int      SetIntValue(const char* name, int v, int rw);      // 0x10065910
    int      SetStringValue(const char* name, const char* v, int rw);   // 0x10065970
    int      SetFloatValue(const char* name, float v, int rw);  // 0x10065A10
    int      ParseValue(const char* name, char* value);         // 0x10065A70
    int      Load();                                            // 0x10065B00
};
