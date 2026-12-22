// samp.dll game layer 0x1009D140–0x1009E2A0: integrity check of the GTA pools, the "Vehicle Select" debug mode
// (mode 10) and the debug script (CreateObject/CreateVehicle/… from a text file).
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../net/Pools.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
inline CGame* Game() { return G<CGame*>(0x1026E8F4); }
inline void* Chat() { return G<void*>(0x1026E8C8); }
inline int& SelectModel() { return G<int>(0x101138D4); }          // model shown in "Vehicle Select"
inline CVehicle*& SelectVehicle() { return G<CVehicle*>(0x1014FCEC); }
inline CCamera*& SelectCamera() { return G<CCamera*>(0x1014FC04); }
inline uint8_t*& SelectPad() { return G<uint8_t*>(0x1014FC00); }
inline void DeleteEntity(void* e) { (*reinterpret_cast<void(__thiscall***)(void*, int)>(e))[0](e, 1); }
// watchdog::Reapply (stdcall, 7 arguments): 0x45 means everything is fine.
inline int WatchdogReapply(int code) { return samp::Stdcall<int>(0x100C4DC0, code, 1, 6, 0xC, 0x11, 2, 0x32); }
}

namespace game {
// ---- integrity check ----
// 0x1009D140 / 0x1009D160: object arrays of GTA's vehicle and ped pools.
uint32_t* __cdecl VehiclePoolObjects() { return **reinterpret_cast<uint32_t***>(0xB74494); }
uint32_t* __cdecl PedPoolObjects() { return **reinterpret_cast<uint32_t***>(0xB74490); }
// 0x1009D180: XOR of n dwords.
uint32_t __cdecl XorDwords(const uint32_t* p, int n) {
    uint32_t r = 0;
    for (int i = 0; i < n; ++i) r ^= p[i];
    return r;
}
// 0x1009D1A0: alternates between storing the hashes of the start of the vehicle pool (2000 dwords) and ped pool (500 dwords)
// and comparing them. A change bumps counter 0x1026E918 and calls the watchdog (anything but 0x45 exits the game).
void __cdecl CheckPoolIntegrity() {
    if (!G<int>(0x1014FAEC)) {
        uint32_t* v = VehiclePoolObjects();
        G<uint32_t>(0x1014FAE0) = v ? XorDwords(v, 2000) : 0;
        uint32_t* p = PedPoolObjects();
        G<uint32_t>(0x1014FAE4) = p ? XorDwords(p, 500) : 0;
        G<int>(0x1014FAEC) = 1;
        return;
    }
    uint32_t a = 0, b = 0;
    if (uint32_t* v = VehiclePoolObjects()) a = XorDwords(v, 2000);
    if (uint32_t* p = PedPoolObjects()) b = XorDwords(p, 500);
    if (G<uint32_t>(0x1014FAE0)) {
        if (G<uint32_t>(0x1014FAE0) != a) {
            ++G<int>(0x1026E918);
            if (WatchdogReapply(0xC) != 0x45) samp::Cdecl<void>(0x100C7FE4, 0);   // crt::Exit
        }
        if (!G<uint8_t>(0x1014FAF0)) ++G<int>(0x1014FAE8);
    }
    if (G<uint32_t>(0x1014FAE4)) {
        if (G<uint32_t>(0x1014FAE4) != b) {
            ++G<int>(0x1026E918);
            if (WatchdogReapply(0xB) != 0x45) samp::Cdecl<void>(0x100C7FE4, 0);
        }
        if (!G<uint8_t>(0x1014FAF0)) ++G<int>(0x1014FAE8);
    }
    G<int>(0x1014FAEC) = 0;
}
// 0x1009D640
void __cdecl SetFlag1014FAF4() { G<int>(0x1014FAF4) = 1; }

// ---- debug mode ----
// 0x1009D990: sets the mode with parameters a, b.
void __cdecl SetDebugMode(int a, int b, int mode) {
    G<int>(0x1014FCA0) = mode;
    G<int>(0x1014FCA4) = a;
    G<int>(0x1014FCA8) = b;
}
// 0x1009D9C0: recreates the preview vehicle at (5, 5, 500).
void __cdecl RespawnSelectVehicle() {
    if (SelectVehicle()) DeleteEntity(SelectVehicle());
    SelectVehicle() = Game()->NewVehicle(SelectModel(), 5.0f, 5.0f, 500.0f, 0.0f, 0);
}
// 0x1009DA00: "Vehicle Select": the vehicle spins in the air, left/right change the model (400–611 without trains
// 537/538), selecting it puts the player into one nearby.
void __cdecl VehicleSelect() {
    if (!G<int>(0x1014FCE8)) {
        SelectPad() = static_cast<uint8_t*>(samp::Cdecl<void*>(0x100A6C70));   // GetPadState
        SelectCamera() = F<CCamera*>(Game(), 4);
        SelectCamera()->SetPosition(-4.0f, -4.0f, 502.0f, 0.0f, 0.0f, 0.0f);
        SelectCamera()->LookAt(5.0f, 5.0f, 500.0f, 1);
        Game()->FindPlayerPed()->Unk_100ABF00(0);
        Game()->DisplayGameText("Vehicle Select", 4000, 6);
        if (SelectVehicle()) DeleteEntity(SelectVehicle());
        SelectVehicle() = Game()->NewVehicle(SelectModel(), 5.0f, 5.0f, 500.0f, 0.0f, 0);
        G<int>(0x1014FCE8) = 1;
    }
    Game()->Unk_100A1680(0);
    CVehicle* veh = SelectVehicle();
    if (veh && F<void*>(veh, 0x40)) {
        veh->SetTurnSpeedVector(VECTOR{0.0f, 0.0f, 0.03f});
        veh->SetMoveSpeedVector(VECTOR{0.0f, 0.0f, 0.0f});
        MATRIX4X4 m;
        SelectVehicle()->GetMatrix(&m);
        m.pos.X = 5.0f;
        m.pos.Y = 5.0f;
        m.pos.Z = 500.0f;
        SelectVehicle()->SetMatrix(m);
        veh = SelectVehicle();
    }
    uint8_t* pad = SelectPad();
    if (F<uint16_t>(pad, 0x1C) && !F<uint16_t>(pad, 0x4C)) {
        if (--SelectModel() == 538) SelectModel() = 536;
        else if (SelectModel() == 399) SelectModel() = 611;
        RespawnSelectVehicle();
        return;
    }
    if (F<uint16_t>(pad, 0x20) && !F<uint16_t>(pad, 0x50)) {
        if (++SelectModel() == 537) SelectModel() = 539;
        else if (SelectModel() == 612) SelectModel() = 400;
        RespawnSelectVehicle();
        return;
    }
    if (!F<uint16_t>(pad, 0x1E) || F<uint16_t>(pad, 0x4E)) return;
    if (veh) DeleteEntity(veh);
    SelectVehicle() = nullptr;
    SelectCamera()->Unk_1009D030();
    G<int>(0x1014FCA0) = 0;
    G<int>(0x1014FCA4) = 0;
    G<int>(0x1014FCA8) = 0;
    if (CPlayerPed* ped = Game()->FindPlayerPed()) {
        MATRIX4X4 m;
        ped->GetMatrix(&m);
        char type[0x14] = {};
        std::sprintf(type, "TYPE_%d", SelectModel());   // unused, same as in the original
        CVehicle* v = Game()->NewVehicle(SelectModel(), m.pos.X - 5.0f, m.pos.Y - 5.0f, m.pos.Z + 1.0f, 0.0f, 0);
        if (v) ped->PutInVehicleSeat(F<int>(v, 0x44), 0);
    }
    SelectCamera()->Unk_1009D120();
    SelectCamera()->Unk_1009D030();
    Game()->FindPlayerPed()->Unk_100ABF00(1);
    Game()->Unk_100A1680(1);
    G<int>(0x1014FCE8) = 0;
}
// 0x1009DD80: runs the debug mode (10 is the vehicle selection).
void __cdecl ProcessDebugMode() {
    if (G<int>(0x1014FCA0) && G<int>(0x1014FCA0) == 10) VehicleSelect();
}

// ---- debug script ----
// 0x1009DDA0: moves the arguments between '(' and ')' to the start of the string. Like the original, it copies one
// character too few and puts the null at the position of the length, so the last character stays as it was.
char* __cdecl ExtractParens(char* s) {
    char* a = std::strchr(s, '(');
    char* b = std::strchr(s, ')');
    if (!a || !b) return nullptr;
    int n = static_cast<int>(b - a);
    std::strncpy(s, a + 1, n - 1);
    s[n] = 0;
    return s;
}
// 0x1009DDF0: CreateObject(model, x, y, z, rx, ry, rz) in the debug object pool (draw distance 300).
void __cdecl ScriptCreateObject(char* args) {
    if (!args) return;
    int model = std::atoi(std::strtok(args, ","));
    float x = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    float y = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    float z = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    float rx = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    float ry = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    float rz = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    CObjectPool* pool = G<CObjectPool*>(0x1014FCFC);
    if (!pool) return;
    pool->New(G<uint16_t>(0x1014FD00), model, VECTOR{x, y, z}, VECTOR{rx, ry, rz}, 300.0f);
    ++G<uint16_t>(0x1014FD00);
}
// 0x1009DF00: CreateVehicle/AddStaticVehicle(model, x, y, z, rot, c1, c2): colors are parsed but not applied.
void __cdecl ScriptCreateVehicle(char* args) {
    if (!args) return;
    int model = std::atoi(std::strtok(args, ","));
    float x = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    float y = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    float z = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    float rot = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    std::atoi(std::strtok(nullptr, ","));
    std::atoi(std::strtok(nullptr, ","));
    void* mem = samp::Cdecl<void*>(0x100C6B0A, 0xB8);   // crt::New samp.dll
    if (mem) static_cast<CVehicle*>(mem)->Construct(model, x, y, z, rot, 0, 0);
}
// 0x1009E010: SetPlayerCameraPos(playerid, x, y, z): the point the player is teleported to at the end.
void __cdecl ScriptSetCameraPos(char* args) {
    if (!args) return;
    std::strtok(args, ",");
    float x = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    float y = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    G<float>(0x1014FCF8) = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    G<float>(0x1014FCF0) = x;
    G<float>(0x1014FCF4) = y;
}
// 0x1009E080 — RemoveBuildingForPlayer(playerid, model, x, y, z, radius).
void __cdecl ScriptRemoveBuilding(char* args) {
    if (!args) return;
    std::strtok(args, ",");
    int model = std::atoi(std::strtok(nullptr, ","));
    float x = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    float y = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    float z = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    float r = static_cast<float>(std::atof(std::strtok(nullptr, ",")));
    samp::Cdecl<void>(0x1009CCC0, model, x, y, z, r);   // game::RemoveBuilding
}
// 0x1009E140 — SetPlayerInterior(playerid, interior).
void __cdecl ScriptSetInterior(char* args) {
    if (!args) return;
    std::strtok(args, ",");
    int interior = std::atoi(std::strtok(nullptr, ","));
    if (CPlayerPed* ped = Game()->FindPlayerPed()) ped->Unk_100ACAB0(interior, 1);
}
// 0x1009E190: finds the handler for a script line by the function name.
void __cdecl ProcessScriptLine(char* line) {
    if (!std::strncmp(line, "CreateObject", 12)) return ScriptCreateObject(ExtractParens(line));
    if (!std::strncmp(line, "CreateVehicle", 13) || !std::strncmp(line, "AddStaticVehicle", 16))
        return ScriptCreateVehicle(ExtractParens(line));
    if (!std::strncmp(line, "SetPlayerCameraPos", 18)) return ScriptSetCameraPos(ExtractParens(line));
    if (!std::strncmp(line, "SetPlayerCameraLookAt", 21)) {
        ExtractParens(line);
        return;
    }
    if (!std::strncmp(line, "RemoveBuildingForPlayer", 23)) return ScriptRemoveBuilding(ExtractParens(line));
    if (!std::strncmp(line, "SetPlayerInterior", 17)) return ScriptSetInterior(ExtractParens(line));
}
// 0x1009E2A0: loads the debug script: noon, its own object pool, the lines of the file, then teleports the player.
void __cdecl LoadDebugScript(const char* path) {
    Game()->SetWorldTime(12, 0);
    samp::Cdecl<void>(0x10067970, Chat(), "DEBUGSCRIPT: Loading %s", path);
    void* mem = samp::Cdecl<void*>(0x100C6B0A, 0x1F44);   // crt::New samp.dll
    G<CObjectPool*>(0x1014FCFC) = mem ? static_cast<CObjectPool*>(mem)->Construct() : nullptr;
    FILE* f = std::fopen(path, "r");
    if (!f) {
        samp::Cdecl<void>(0x10067970, Chat(), "DEBUGSCRIPT: I can't open %s", path);
        return;
    }
    char line[0x100];
    while (!std::feof(f)) {
        std::fgets(line, sizeof line, f);
        ProcessScriptLine(line);
    }
    std::fclose(f);
    if (CPlayerPed* ped = Game()->FindPlayerPed())
        ped->Teleport(G<float>(0x1014FCF0), G<float>(0x1014FCF4), G<float>(0x1014FCF8));
}
} // namespace game

void InjectDebugModeHooks() {
    RH_FN("game::VehiclePoolObjects",   0x1009D140, &game::VehiclePoolObjects);
    RH_FN("game::PedPoolObjects",       0x1009D160, &game::PedPoolObjects);
    RH_FN("game::XorDwords",            0x1009D180, &game::XorDwords);
    RH_FN("game::CheckPoolIntegrity",   0x1009D1A0, &game::CheckPoolIntegrity);
    RH_FN("game::SetFlag1014FAF4",      0x1009D640, &game::SetFlag1014FAF4);
    RH_FN("game::SetDebugMode",         0x1009D990, &game::SetDebugMode);
    RH_FN("game::RespawnSelectVehicle", 0x1009D9C0, &game::RespawnSelectVehicle);
    RH_FN("game::VehicleSelect",        0x1009DA00, &game::VehicleSelect);
    RH_FN("game::ProcessDebugMode",     0x1009DD80, &game::ProcessDebugMode);
    RH_FN("game::ExtractParens",        0x1009DDA0, &game::ExtractParens);
    RH_FN("game::ScriptCreateObject",   0x1009DDF0, &game::ScriptCreateObject);
    RH_FN("game::ScriptCreateVehicle",  0x1009DF00, &game::ScriptCreateVehicle);
    RH_FN("game::ScriptSetCameraPos",   0x1009E010, &game::ScriptSetCameraPos);
    RH_FN("game::ScriptRemoveBuilding", 0x1009E080, &game::ScriptRemoveBuilding);
    RH_FN("game::ScriptSetInterior",    0x1009E140, &game::ScriptSetInterior);
    RH_FN("game::ProcessScriptLine",    0x1009E190, &game::ProcessScriptLine);
    RH_FN("game::LoadDebugScript",      0x1009E2A0, &game::LoadDebugScript);
}
