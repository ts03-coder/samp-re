// std::string from the MSVC 7.1 STL (VS .NET 2003), as it is stored inside samp.dll's objects.
// A modern std::string has a different layout, so it can't be used in rebuilt structures.
// Use this type as long as the object is shared with the original.
//
// Layout: [allocator 4][union{buf[16], ptr}][size][capacity]. A short string
// (capacity < 16) is stored in the built-in buffer.
#pragma once
#include "Base.h"
#include "OrigCrt.h"

namespace msvc71 {

#pragma pack(push, 1)
struct string {
    uint32_t _alloc;
    union { char buf[16]; char* ptr; } _bx;
    uint32_t size;
    uint32_t capacity;

    const char* c_str() const { return capacity < 16 ? _bx.buf : _bx.ptr; }
    // 0x1000B470: basic_string::assign(const char*, size_t), __thiscall
    void assign(const char* s, size_t n) { samp::Thiscall<void>(0x1000B470, this, s, n); }
    // The constructor and the destructor's _Tidy(true), which the original inlines.
    char* _Myptr() { return capacity < 16 ? _bx.buf : _bx.ptr; }

    // Rebuilt Dinkumware methods (core/Msvc71String.cpp), called by their original addresses.
    string* erase(size_t off, size_t count) { return samp::Thiscall<string*>(0x1000AD60, this, off, count); }
    void _Copy(size_t newsize, size_t oldlen) { samp::Thiscall<void>(0x1000ADE0, this, newsize, oldlen); }
    bool    _Grow(size_t newsize, bool trim);                                 // 0x1000B1A0
    string* assign_substr(const string* right, size_t off, size_t count) {
        return samp::Thiscall<string*>(0x1000B380, this, right, off, count);
    }
    string* assign_ptr(const char* ptr, size_t count) { return samp::Thiscall<string*>(0x1000B470, this, ptr, count); }
    string* insert(size_t off, size_t count, char ch);                        // 0x10057BF0
    string* construct_sz(const char* ptr);                                    // 0x10057F60 basic_string(const char*)
    char**  erase_range(char** result, char* first, char* last);              // 0x10057B90 erase(iterator, iterator)
    string* append_substr(const string* right, size_t off, size_t count) {
        return samp::Thiscall<string*>(0x100617F0, this, right, off, count);
    }
    string* append_ptr(const char* ptr, size_t count) { return samp::Thiscall<string*>(0x100618E0, this, ptr, count); }
    string* append_sz(const char* ptr);                                       // 0x100619F0
    string* operator_add_assign(const char* ptr);                             // 0x10061A20
    void    destroy();                                                        // 0x10013B30 ~basic_string
    void init() { capacity = 15; size = 0; _bx.buf[0] = 0; }
    // Inlined basic_string(const basic_string&).
    void construct_copy(const string* other) {
        init();
        assign_substr(other, 0, 0xFFFFFFFF);
    }
    void tidy() {
        if (capacity > 15) samp::crt::Delete(_bx.ptr);
        capacity = 15;
        size = 0;
        _bx.buf[0] = 0;
    }

    // Implementations of the methods above that are called through their original addresses.
    string* eraseImpl(size_t off, size_t count);
    void _CopyImpl(size_t newsize, size_t oldlen);
    string* assign_substrImpl(const string* right, size_t off, size_t count);
    string* assign_ptrImpl(const char* ptr, size_t count);
    string* append_substrImpl(const string* right, size_t off, size_t count);
    string* append_ptrImpl(const char* ptr, size_t count);
};
#pragma pack(pop)
VALIDATE_SIZE(string, 0x1C);
VALIDATE_OFFSET(string, capacity, 0x18);

namespace orig {
inline string* ConcatSz(string* result, const string* left, const char* right) {
    return samp::Cdecl<string*>(0x10061A50, result, left, right);
}
}
} // namespace msvc71
