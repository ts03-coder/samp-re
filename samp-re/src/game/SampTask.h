// Wrappers for GTA tasks (CSampTask and its subclasses), see util/ScriptAndTasks.cpp.
#pragma once
#include "CGame.h"
#include "../core/OrigCrt.h"

class CSampTask {
public:
    CSampTask* Construct();                       // 0x100B1CF0
    void       Destruct();                        // 0x100B1D10
    void       CreateTask(int size);              // 0x100B1D20
    void       AttachTask(void* task);            // 0x100B1D50
    void       DestroyTask();                     // 0x100B1D70
    void       ApplyToPed(CPlayerPed* ped);       // 0x100B1DD0
    int        GetTaskType();                     // 0x100B1E30
    int        IsTaskNone();                      // 0x100B1E50
    int        IsSimpleTask();                    // 0x100B1E70
    CSampTask* ScalarDelete(uint8_t flags);       // 0x100B20B0
    CSampTask* ConstructSized(int size);          // 0x100B20D0
    CSampTask* ConstructFrom(void* task);         // 0x100B2100
    CSampTask* Clone();                           // 0x100B2120
    // subclasses
    CSampTask* ConstructKill();                   // 0x100B1EA0 (vtable 0x100ED300)
    CSampTask* ConstructKillFrom(void* task);     // 0x100B1EF0
    void       DestructKill();                    // 0x100B1F20
    CSampTask* ScalarDeleteKill(uint8_t flags);   // 0x100B2160
    CSampTask* ConstructB(int a, int b);          // 0x100B1F80 (vtable 0x100ED31C)
    CSampTask* ConstructC() { return samp::Thiscall<CSampTask*>(0x100B1FD0, this); }   // (vtable 0x100ED338)
    CSampTask* ConstructD(int a, int b, int c, int d, int e);   // 0x100B2010 (vtable 0x100ED354)
    CSampTask* ConstructE(int a, int b, int c, int d, int e);   // 0x100B2060 (vtable 0x100ED370)
    CSampTask* ScalarDelete_100B2180(uint8_t flags);
    void       Destruct_100B21A0();
    CSampTask* ScalarDelete_100B21B0(uint8_t flags);
    void       Destruct_100B21D0();
    CSampTask* ScalarDelete_100B21E0(uint8_t flags);
    void       Destruct_100B2200();
    CSampTask* ScalarDelete_100B2210(uint8_t flags);
    void       Destruct_100B2230();

    // Implementations of the methods above that are called through their original addresses.
    CSampTask* ConstructCImpl();
private:
    uintptr_t   m_vtable;       // +0x00
    int         m_bOwnsTask;    // +0x04 we created the task
    CPlayerPed* m_pPed;         // +0x08
    void*       m_pTask;        // +0x0C GTA task

    void* Task() { return m_pTask; }
    template <typename R, size_t Off, typename... A> R TaskV(A... a) {
        void* t = Task();
        return (*reinterpret_cast<R(__thiscall***)(void*, A...)>(t))[Off / 4](t, a...);
    }
    CSampTask* DeleteIf(uint8_t flags) {
        if (flags & 1) samp::crt::Delete(this);
        return this;
    }
    void InitFields(uintptr_t vtbl) {
        m_vtable = samp::VA(vtbl);
        m_pPed = nullptr;
    }
};
