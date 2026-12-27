// MSVC 7.1 compiler helpers that ended up in samp.dll.
#include "Base.h"
#include "Hook.h"

namespace msvc71 {
using CtorFn = void(__thiscall*)(void*);
void __stdcall VectorConstructorIterator(char* ptr, unsigned size, int count, CtorFn ctor);
}

// 0x1002C6A0: `vector constructor iterator' (??_H): calls ctor for count elements of the given size.
void __stdcall msvc71::VectorConstructorIterator(char* ptr, unsigned size, int count, CtorFn ctor) {
    while (--count >= 0) {
        ctor(ptr);
        ptr += size;
    }
}

void InjectCompilerHelperHooks() {
    RH_FN("msvc71::VectorConstructorIterator", 0x1002C6A0, &msvc71::VectorConstructorIterator);
}
