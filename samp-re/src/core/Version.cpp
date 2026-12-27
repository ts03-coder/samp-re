#include "Version.h"
#include "Log.h"

namespace samp::version {

bool Detect() {
    HMODULE mod = GetModuleHandleA("samp.dll");
    if (!mod) return false;
    auto base = reinterpret_cast<uintptr_t>(mod);
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    auto* nt  = reinterpret_cast<IMAGE_NT_HEADERS32*>(base + dos->e_lfanew);
    const uint32_t ep = nt->OptionalHeader.AddressOfEntryPoint;
    const uint32_t ts = nt->FileHeader.TimeDateStamp;
    if (ep != kEntryPointRva || ts != kTimeDateStamp) {
        log::Write("unsupported samp.dll: EP=0x%X TS=0x%X (need 0.3.7-R3-1)", ep, ts);
        return false;
    }
    g_base = base;
    log::Write("samp.dll 0.3.7-R3-1 at 0x%08X", static_cast<unsigned>(base));
    return true;
}

} // namespace samp::version
