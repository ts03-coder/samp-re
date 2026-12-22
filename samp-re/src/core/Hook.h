// Reversible hooks (inspired by ReversibleHooks from gta-reversed, but written from scratch).
// Every rebuilt function is registered under a name. Installing a hook writes `jmp <our function>` at the start of
// the original one. A hook can be turned off at run time to compare the behavior with the original.
#pragma once
#include "Base.h"
#include <string>
#include <vector>
#include <array>

namespace samp::hooks {

struct Hook {
    std::string name;       // "CNetGame::UpdateNetwork"
    uintptr_t   origAddr;   // address in the original image (0x10xxxxxx)
    void*       impl;       // our function
    bool        enabled  = false;
    bool        wanted   = true;  // enable in InstallAll()
    std::array<uint8_t, 5> saved{};
};

std::vector<Hook>& Registry();

// Registers a hook without installing it. Returns its index.
size_t Add(const char* name, uintptr_t origAddr, void* impl, bool enabledByDefault = true);

bool Enable(Hook& h);
bool Disable(Hook& h);
void InstallAll();
void VerifyAll(const char* when);   // logs our jmps that someone else has overwritten since
void UninstallAll();
Hook* Find(const char* name);

// Reads samp-re.ini: in the [hooks] section, `Name=0` turns a hook off.
void LoadConfig(const char* iniPath);

} // namespace samp::hooks

// Shortcuts for registering hooks inside each module's InjectHooks().
#define RH_FN(name, addr, fn)        ::samp::hooks::Add(name, addr, reinterpret_cast<void*>(fn))
#define RH_METHOD(name, addr, mfn)   ::samp::hooks::Add(name, addr, ::samp::FnPtr(mfn))
