// std::string (Dinkumware, MSVC 7.1) from samp.dll, rebuilt to replace the library code.
// See Msvc71String.h for the layout and semantics. Memory only goes through samp's CRT (crt::New/Delete) because strings
// are shared with the original code. _Xran/_Xlen (0x100C6B6D/0x100C6BC5) throw samp's CRT exceptions.
// The original inlines _Grow everywhere (nobody calls 0x1000B1A0), so it is inline here too: Grow().
#include "Msvc71String.h"
#include "Hook.h"
#include <cstring>

namespace msvc71 {
namespace {
constexpr size_t kNpos = static_cast<size_t>(-1);
constexpr size_t kMaxSize = static_cast<size_t>(-2);
inline void Xran(string* s) { samp::Thiscall<void>(0x100C6B6D, s); }   // _String_base::_Xran
inline void Xlen(string* s) { samp::Thiscall<void>(0x100C6BC5, s); }   // _String_base::_Xlen
inline void Eos(string* s, size_t n) {
    s->size = n;
    s->_Myptr()[n] = 0;
}
// Inlined _Grow(newsize, false): not enough room means _Copy, an empty string just gets its terminator.
inline bool Grow(string* s, size_t newsize) {
    if (kMaxSize < newsize) Xlen(s);
    if (s->capacity < newsize) s->_Copy(newsize, s->size);
    else if (newsize == 0) Eos(s, 0);
    return newsize > 0;
}
inline bool Inside(string* s, const char* ptr) {
    return !(ptr < s->_Myptr() || s->_Myptr() + s->size <= ptr);
}
}
} // namespace msvc71

using msvc71::string;

string* msvc71::string::eraseImpl(size_t off, size_t count) {
    if (size < off) Xran(this);
    if (size - off < count) count = size - off;
    if (count > 0) {
        std::memmove(_Myptr() + off, _Myptr() + off + count, size - off - count);
        Eos(this, size - count);
    }
    return this;
}

// Allocates a buffer for newsize (with 1.5x spare room) and moves oldlen characters. If new throws, tries again with exactly
// newsize; if that fails as well, the string is cleared and the exception goes on.
void msvc71::string::_CopyImpl(size_t newsize, size_t oldlen) {
    size_t newres = newsize | 15;
    if (kMaxSize < newres) newres = newsize;
    else if (newres / 3 < capacity / 2 && capacity <= kMaxSize - capacity / 2) newres = capacity + capacity / 2;
    char* ptr;
    try {
        ptr = static_cast<char*>(samp::crt::New(newres + 1));
    } catch (...) {
        newres = newsize;
        try {
            ptr = static_cast<char*>(samp::crt::New(newsize + 1));
        } catch (...) {
            tidy();
            throw;
        }
    }
    if (oldlen > 0) std::memcpy(ptr, _Myptr(), oldlen);
    if (capacity > 15) samp::crt::Delete(_bx.ptr);
    _bx.buf[0] = 0;
    _bx.ptr = ptr;
    capacity = static_cast<uint32_t>(newres);
    Eos(this, oldlen);
}

bool msvc71::string::_Grow(size_t newsize, bool trim) {
    if (kMaxSize < newsize) Xlen(this);
    if (capacity < newsize) {
        _Copy(newsize, size);
    } else if (trim && newsize < 16) {
        // _Tidy(true, min(newsize, size)): go back to the built-in buffer
        const size_t keep = newsize < size ? newsize : size;
        if (capacity > 15) {
            char* ptr = _bx.ptr;
            if (keep > 0) std::memcpy(_bx.buf, ptr, keep);
            samp::crt::Delete(ptr);
        }
        capacity = 15;
        Eos(this, keep);
    } else if (newsize == 0) {
        Eos(this, 0);
    }
    return newsize > 0;
}

string* msvc71::string::assign_substrImpl(const string* right, size_t off, size_t count) {
    if (right->size < off) Xran(this);
    size_t num = right->size - off;
    if (count < num) num = count;
    if (this == right) {
        erase(off + num, kNpos);
        erase(0, off);
    } else if (Grow(this, num)) {
        std::memcpy(_Myptr(), const_cast<string*>(right)->_Myptr() + off, num);
        Eos(this, num);
    }
    return this;
}

string* msvc71::string::assign_ptrImpl(const char* ptr, size_t count) {
    if (Inside(this, ptr))
        return assign_substr(this, static_cast<size_t>(ptr - _Myptr()), count);
    if (Grow(this, count)) {
        std::memcpy(_Myptr(), ptr, count);
        Eos(this, count);
    }
    return this;
}

string* msvc71::string::insert(size_t off, size_t count, char ch) {
    if (size < off) Xran(this);
    if (kNpos - size <= count) Xlen(this);
    if (count > 0) {
        const size_t num = size + count;
        if (Grow(this, num)) {
            std::memmove(_Myptr() + off + count, _Myptr() + off, size - off);
            std::memset(_Myptr() + off, ch, count);
            Eos(this, num);
        }
    }
    return this;
}

string* msvc71::string::append_substrImpl(const string* right, size_t off, size_t count) {
    if (right->size < off) Xran(this);
    size_t num = right->size - off;
    if (num < count) count = num;
    if (kNpos - size <= count) Xlen(this);
    if (count > 0) {
        const size_t newsize = size + count;
        if (Grow(this, newsize)) {
            std::memcpy(_Myptr() + size, const_cast<string*>(right)->_Myptr() + off, count);
            Eos(this, newsize);
        }
    }
    return this;
}

string* msvc71::string::append_ptrImpl(const char* ptr, size_t count) {
    if (Inside(this, ptr))
        return append_substr(this, static_cast<size_t>(ptr - _Myptr()), count);
    if (kNpos - size <= count) Xlen(this);
    if (count > 0) {
        const size_t newsize = size + count;
        if (Grow(this, newsize)) {
            std::memcpy(_Myptr() + size, ptr, count);
            Eos(this, newsize);
        }
    }
    return this;
}

string* msvc71::string::append_sz(const char* ptr) {
    return append_ptr(ptr, std::strlen(ptr));
}

string* msvc71::string::operator_add_assign(const char* ptr) {
    return append_ptr(ptr, std::strlen(ptr));
}

void msvc71::string::destroy() { tidy(); }

namespace msvc71 {
// 0x10061A50: operator+(const string&, const char*). The result is returned through a hidden parameter.
string* __cdecl ConcatSz(string* result, const string* left, const char* right) {
    string tmp;
    tmp.init();
    try {
        tmp.assign_substr(left, 0u, kNpos);
        string* sum = tmp.append_ptr(right, std::strlen(right));
        result->init();
        result->assign_substr(sum, 0u, kNpos);
    } catch (...) {
        tmp.tidy();
        throw;
    }
    tmp.tidy();
    return result;
}
// 0x10057F60
string* msvc71::string::construct_sz(const char* ptr) {
    init();
    assign_ptr(ptr, std::strlen(ptr));
    return this;
}
// 0x10057B90: in 7.1 an iterator is a pointer, and a null one becomes offset 0.
char** msvc71::string::erase_range(char** result, char* first, char* last) {
    const size_t off = first ? static_cast<size_t>(first - _Myptr()) : 0;
    const size_t count = last ? static_cast<size_t>(last - first) : 0;
    erase(off, count);
    *result = _Myptr() + off;
    return result;
}
} // namespace msvc71

void InjectMsvc71StringHooks() {
    RH_METHOD("std::string::string(char)", 0x10057F60, &msvc71::string::construct_sz);
    RH_METHOD("std::string::erase(iterator)", 0x10057B90, &msvc71::string::erase_range);
    RH_METHOD("std::string::erase", 0x1000AD60, &msvc71::string::eraseImpl);
    RH_METHOD("std::string::_Copy", 0x1000ADE0, &msvc71::string::_CopyImpl);
    RH_METHOD("std::string::_Grow", 0x1000B1A0, &msvc71::string::_Grow);
    RH_METHOD("std::string::assign_substr", 0x1000B380, &msvc71::string::assign_substrImpl);
    RH_METHOD("std::string::assign", 0x1000B470, &msvc71::string::assign_ptrImpl);
    RH_METHOD("std::string::insert", 0x10057BF0, &msvc71::string::insert);
    RH_METHOD("std::string::append_substr", 0x100617F0, &msvc71::string::append_substrImpl);
    RH_METHOD("std::string::append", 0x100618E0, &msvc71::string::append_ptrImpl);
    RH_METHOD("std::string::append_sz", 0x100619F0, &msvc71::string::append_sz);
    RH_METHOD("std::string::operator+=", 0x10061A20, &msvc71::string::operator_add_assign);
    RH_FN("std::operator+", 0x10061A50, &msvc71::ConcatSz);
    RH_METHOD("std::string::~string", 0x10013B30, &msvc71::string::destroy);
}
