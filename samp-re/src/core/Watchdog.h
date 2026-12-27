// The game loop watchdog, which also re-applies the gta_sa.exe patches (module main).
// FUN_100C4DC0 ALWAYS returns 0x45. Along the way it rewrites the NOPs at 0x541DF5 and the `ret` at 0x6194A0
// and calls the functions that patch the game again. So the `_exit(0)` branches in its callers can never
// run; they are only there to obscure how the patches are protected.
#pragma once
#include "Base.h"

namespace samp::watchdog {
inline double Tick()                 { return Cdecl<double>(0x100C4CB0); }   // QPC/timeGetTime timer, the result is ignored
inline int    Counter(bool check)    { return Cdecl<int>(0x100C4F40, static_cast<int>(check)); }
inline int    Reapply(int tag)       { return Stdcall<int>(0x100C4DC0, tag, 1, 6, 0xC, 0x11, 2, 0x32); }   // stdcall (ret 0x1C)
inline int&   FirstRunFlag()         { return Var<int>(0x10117480); }       // 0x45 until the first Counter()
}
