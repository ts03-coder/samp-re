// CPlayerPed: parachute, aim height, dances, drinks/cigarettes and drunkenness, phone, fighting style, urinating.
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include <cmath>
#include <cstring>

namespace {
using game::orig::ScriptCommand;
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline uint8_t*& Ped(CPlayerPed* p) { return F<uint8_t*>(p, 0x2A4); }
inline uint8_t PlayerNum(CPlayerPed* p) { return F<uint8_t>(p, 0x2B0); }
inline uint32_t& PedFlags(uint8_t* gta) { return F<uint32_t>(gta, 0x46C); }
inline uint8_t* Intelligence(uint8_t* gta) { return F<uint8_t*>(gta, 0x47C); }
inline double D(float f) { return static_cast<double>(f); }
inline void* GetPedFromRef(int h)  { return samp::Stdcall<void*>(0x100B32E0, h); }
inline bool IsPedRefValid(CPlayerPed* p) { return GetPedFromRef(p->GtaHandle()) != nullptr; }
inline void* GetObjectFromRef(int h) { return samp::Stdcall<void*>(0x100B33A0, h); }
inline uint8_t* FindPlayerPedGta() { return samp::Cdecl<uint8_t*>(0x100B33D0); }
inline int GetModelAnimGroup(int model) { return samp::Cdecl<int>(0x100B3870, model); }
inline int GetTaskType(void* task) { return samp::Cdecl<int>(0x100B3810, task); }
inline void* GetSubTask(void* task) { return samp::Cdecl<void*>(0x100B37C0, task); }
inline int OrigRand() { return samp::Cdecl<int>(0x100CB8B6); }   // rand() from the original CRT (shares the srand state)

constexpr uintptr_t kDetachObject = 0x100ED00C;      // 0x0682 "ifffi"
constexpr uintptr_t kPlayObjectAnim = 0x100ECFBC;    // 0x075A "issfii"
const char* const kParachuteLib = "PARACHUTE";
inline const char* Str(uintptr_t a) { return reinterpret_cast<const char*>(samp::VA(a)); }
}

// 0x100ACBB0: removes the parachute object (0x0682 + 0x09A2) once the parachute is no longer in hand.
void CPlayerPed::Unk_100ACBB0() {
    if (!IsPedRefValid(this) || !Unk_1009ECC0() || !F<int>(this, 0x2B9) || GetCurrentWeapon() == 46) return;
    ScriptCommand(kDetachObject, F<int>(this, 0x2B9), 0.0, 0.0, 0.0, 0);
    ScriptCommand(0x100ECFF8, F<int>(this, 0x2B9));
    F<int>(this, 0x2B9) = 0;
}

// 0x100ACC40: parachute object (model 3131) on the back, opening animation.
int CPlayerPed::CreateParachuteObject() {
    int& obj = F<int>(this, 0x2B9);
    if (obj) return 1;
    MATRIX4X4 m;
    GetMatrix(&m);
    ScriptCommand(0x100ECE54, 3131, D(m.pos.X), D(m.pos.Y), D(m.pos.Z), &obj);   // 0x0107 create_object
    if (!GetObjectFromRef(obj)) {
        obj = 0;
        return 0;
    }
    ScriptCommand(0x100ECFD0, obj, GtaHandle(), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);   // 0x069B attach_object_to_char
    ScriptCommand(0x100ECFE4, obj, 0);
    ScriptCommand(0x100ED020, obj, 0.0);
    ScriptCommand(kPlayObjectAnim, obj, "PARA_OPEN_O", kParachuteLib, 1000.0, 0, 1);
    ScriptCommand(0x100ECFE4, obj, 1);
    ScriptCommand(0x100ED020, obj, 1.0);
    return 1;
}

// 0x100ACD90: matches the parachute object's animations to the ped's.
void CPlayerPed::ProcessParachuteAnim(const char* anim) {
    if (!Ped(this) || !IsPedRefValid(this)) return;
    int weapon;
    ScriptCommand(0x100ECE04, GtaHandle(), &weapon);
    if (static_cast<uint8_t>(weapon) != 46) return;
    if (!std::strcmp(anim, "PARA_OPEN")) {
        if (!CreateParachuteObject()) return;
        MATRIX4X4 m;
        GetMatrix(&m);
        if (!FindPlayerPedGta()) return;
        const float* p = F<float*>(FindPlayerPedGta(), 0x14) + 12;
        double x = (D(m.pos.X) - p[0]) * 0.1f + p[0];
        double y = (D(m.pos.Y) - p[1]) * 0.1f + p[1];
        double z = (D(m.pos.Z) - p[2]) * 0.1f + p[2];
        ScriptCommand(0x100ECE68, x, y, z, 1039);   // 0x018C opening sound
        return;
    }
    static const struct { const char* ped; const char* obj; int loop; } kAnims[] = {
        {"PARA_DECEL", "PARA_DECEL_O", 1},   {"PARA_FLOAT", "PARA_FLOAT_O", 1},         {"PARA_STEERR", "PARA_STEERR_O", 1},
        {"PARA_STEERL", "PARA_STEERL_O", 1}, {"PARA_LAND_WATER", "PARA_LAND_WATER_O", 0},
    };
    for (const auto& a : kAnims) {
        if (std::strcmp(anim, a.ped)) continue;
        if (CreateParachuteObject()) ScriptCommand(kPlayObjectAnim, F<int>(this, 0x2B9), a.obj, kParachuteLib, 1.0, a.loop, 1);
        return;
    }
}

// 0x100ACFD0
int CPlayerPed::Unk_100ACFD0() {
    uint8_t* g = Ped(this);
    return g && (PedFlags(g) & 3) ? 1 : 0;
}

// 0x100ACFF0: forgets the last damage.
void CPlayerPed::Unk_100ACFF0() {
    uint8_t* g = Ped(this);
    if (!g) return;
    F<void*>(g, 0x764) = nullptr;
    F<int>(Ped(this), 0x760) = 0xFF;
}

// 0x100AD020: loads the weapon model (CPed, by CWeaponInfo::m_nModelId).
void CPlayerPed::Unk_100AD020(int weapon) {
    uint8_t* g = Ped(this);
    if (!g) return;
    uint8_t* info = reinterpret_cast<uint8_t*>(samp::pGame()->Unk_100A0CB0(weapon, 1));
    samp::Thiscall<void>(0x5E3990, g, F<int>(info, 0xC));
}

// 0x100AD060: aim height (CPlayerData +0x54).
float CPlayerPed::GetAimZ() {
    uint8_t* g = Ped(this);
    if (!g) return 0.0f;
    return F<float>(F<uint8_t*>(g, 0x480), 0x54);
}

// 0x100AD0A0: only finite values within −100..100.
void CPlayerPed::SetAimZ(float z) {
    if (std::isnan(D(z)) || z > 100.0f || z < -100.0f) return;
    if (uint8_t* g = Ped(this)) F<float>(F<uint8_t*>(g, 0x480), 0x54) = z;
}

// 0x100AD110 / 0x100AD120
int CPlayerPed::Unk_100AD110() { return F<int>(Ped(this), 0x584); }
int CPlayerPed::Unk_100AD120() { return F<int>(Ped(this), 0x568); }

// 0x100AD130 / 0x100AD150
int CPlayerPed::Unk_100AD130() {
    uint8_t* g = Ped(this);
    return g ? GetModelAnimGroup(F<uint16_t>(g, 0x22)) : -1;
}
int CPlayerPed::Unk_100AD150() {
    uint8_t* g = Ped(this);
    return g ? samp::Cdecl<int>(0x100B38F0, static_cast<int>(F<uint16_t>(g, 0x22))) : -1;
}

// 0x100AD170
int CPlayerPed::Unk_100AD170() {
    if (!Ped(this) || !Unk_1009ECC0()) return 0;
    return F<void*>(Intelligence(Ped(this)), 0x10) ? 1 : 0;
}

// 0x100AD1B0: the active task tree contains task 0x191.
int CPlayerPed::Unk_100AD1B0() {
    uint8_t* g = Ped(this);
    if (!g || *reinterpret_cast<uintptr_t*>(g) == 0x863C40 || !F<void*>(g, 0x18)) return 0;
    void* task = F<void*>(Intelligence(g), 0x10);
    if (!task) return 0;
    if (GetTaskType(task) == 0x191) return 1;
    for (void* sub = GetSubTask(task); sub; sub = GetSubTask(sub))
        if (GetTaskType(sub) == 0x191) return 1;
    return 0;
}

// 0x100AD240: dance 0..3 (animations come from tables 0x10116DC0/0x10116E00, 16 bytes per entry).
void CPlayerPed::StartDancing(int style) {
    if (style < 0 || style > 3) return;
    F<int>(this, 0x2D2) = 1;
    F<int>(this, 0x2D6) = style;
    if (PlayerNum(this)) return;
    ApplyAnimation(Str(0x10116E00 + style * 16), Str(0x10116DC0 + style * 16), 16.0f, 1, 0, 0, 0, -1);
}

// 0x100AD290
void CPlayerPed::StopDancing() {
    F<int>(this, 0x2D2) = 0;
    MATRIX4X4 m;
    GetMatrix(&m);
    Teleport(m.pos.X, m.pos.Y, m.pos.Z);
}

// 0x100AD2D0
int CPlayerPed::IsDancing() { return F<int>(this, 0x2D2) != 0; }

// 0x100AD2E0: dance move animation (female skins have their own), "" when not dancing.
const char* CPlayerPed::GetDanceMoveAnim(int move) {
    if (!F<int>(this, 0x2D2)) return Str(0x100E59C9);
    int style = F<int>(this, 0x2D6);
    if (style >= 0 && style <= 2) {
        uint8_t* g = Ped(this);
        if ((g && GetModelAnimGroup(F<uint16_t>(g, 0x22)) == 5) || Unk_100AD130() == 22) return Str(0x10116E40 + move * 16);
        return Str(0x10116F40 + move * 16);
    }
    if (style == 3) return Str(0x10117040 + move * 16);
    return Str(0x100E59C9);
}

// 0x100AD370: removes the bottle/cigarette (0x070A) and clears the animation.
void CPlayerPed::Unk_100AD370() {
    int& obj = F<int>(this, 0x2C5);
    if (obj) {
        ScriptCommand(0x100ED0E8, GtaHandle(), obj, 0.0, 0.0, 0.0, 6, 16, "NULL", "NULL", 0);
        obj = 0;
    }
    MATRIX4X4 m;
    GetMatrix(&m);
    Teleport(m.pos.X, m.pos.Y, m.pos.Z);
    F<int>(this, 0x2C1) = 0;
}

// 0x100AD400
int CPlayerPed::GetStuffType() { return F<int>(this, 0x2C1); }

// 0x100AD410: takes a sip/puff on the fire button; drinks raise the drunk level (up to 50000).
int CPlayerPed::Unk_100AD410() {
    if (!F<int>(this, 0x2C1) || !Ped(this) || !Unk_1009ECC0()) return 0;
    uint8_t* pad = PlayerNum(this) ? samp::Cdecl<uint8_t*>(0x100A6C90, static_cast<int>(PlayerNum(this)))
                                   : reinterpret_cast<uint8_t*>(game::orig::GetPadState());
    SetArmedWeapon(0, 0);
    if (PlayerNum(this) || Unk_100AD170() || !F<uint16_t>(pad, 0x22)) return 0;
    int type = F<int>(this, 0x2C1);
    if (type == 1 || type == 2 || type == 3) {
        bool female = Unk_100AD130() == 5 || Unk_100AD130() == 22;
        ApplyAnimation(female ? "dnk_stndF_loop" : "dnk_stndM_loop", "BAR", 4.0f, 0, 0, 0, 0, -1);
        if (F<int>(this, 0x2C1) != 3) {
            int& drunk = F<int>(this, 0x2C9);
            drunk += 1250;
            if (drunk > 50000) drunk = 50000;
        }
        return 1;
    }
    if (type == 4) {
        ApplyAnimation("smkcig_prtl", "GANGS", 700.0f, 0, 0, 0, 0, 2750);
        return 1;
    }
    return 0;
}

// 0x100AD560: drunkenness: blur (0x052C) and swaying steering when driving; the level drops by 1 per frame.
void CPlayerPed::Unk_100AD560() {
    int& drunk = F<int>(this, 0x2C9);
    if (drunk > 2000) {
        if (PlayerNum(this)) return;
        int blur = static_cast<int>(static_cast<double>(drunk) * 0.02f);
        if (blur > 250) blur = 250;
        else if (blur < 5) blur = 0;
        ScriptCommand(0x100ED0D4, 0, blur);
        uint8_t* g = Ped(this);
        if (drunk > 2000 && g && (PedFlags(g) & 0x100) && !IsAPassenger()) {
            uint8_t* veh = F<uint8_t*>(g, 0x58C);
            uint32_t& last = G<uint32_t>(0x1026B15C);
            if (veh && (!last || GetTickCount() - last > 200)) {
                float steer = 0.0f;
                int r = OrigRand() % 40;
                if (r >= 20) {
                    if (r > 30) steer = drunk < 5000 ? 0.012f : 0.015f;
                    else steer = drunk < 5000 ? -0.012f : -0.015f;
                }
                if (game::orig::FloatDifference(F<float>(veh, 0x44), 0.0f) > 0.05f ||
                    game::orig::FloatDifference(F<float>(veh, 0x48), 0.0f) > 0.05f)
                    F<float>(veh, 0x58) = static_cast<float>(D(steer) + F<float>(veh, 0x58));
                last = GetTickCount();
            }
        }
        --drunk;
        return;
    }
    if (PlayerNum(this)) return;
    if (drunk > 0) --drunk;
    ScriptCommand(0x100ED0D4, 0, 0);
}

// 0x100AD710 / 0x100AD720
int CPlayerPed::GetDrunkLevel() { return F<int>(this, 0x2C9); }
void CPlayerPed::Unk_100AD720(int v) { F<int>(this, 0x2C9) = v; }

// 0x100AD730
void CPlayerPed::Unk_100AD730(int, int, int) {}

// 0x100AD740: CTaskComplexFollow… from GTA's task pool (0xC15448).
void CPlayerPed::TaskFollow(const char* task, int a, int time, int b, VECTOR* pos, int c, float radius, int d, int e, int f) {
    uint8_t* g = Ped(this);
    if (!g) return;
    samp::Thiscall<void>(0x618970, reinterpret_cast<void*>(0xC15448), task, g, a, time, b, pos, c, radius, d, e, f);
}

// 0x100AD790: deletes the task in slot +0x2C.
void CPlayerPed::Unk_100AD790() {
    uint8_t* g = Ped(this);
    if (!g) return;
    void* task = F<void*>(Intelligence(g), 0x2C);
    G<void*>(0x1026B158) = task;
    if (!task) return;
    samp::Thiscall<void>(0x639330, G<void*>(0x1026B158), 1);
    F<void*>(Intelligence(Ped(this)), 0x2C) = nullptr;
}

// 0x100AD7E0: phone (0x0729).
void CPlayerPed::Unk_100AD7E0(int v) {
    if (!Ped(this)) return;
    F<int>(this, 0x48) = v;
    ScriptCommand(0x100ED048, GtaHandle(), v);
}

// 0x100AD810
int CPlayerPed::IsUsingCellphone() { return F<int>(this, 0x48); }

// 0x100AD820
int CPlayerPed::Unk_100AD820() {
    uint8_t* g = Ped(this);
    return g ? F<uint8_t>(g, 0x72D) : 0;
}

// 0x100AD840: fighting style (0x07FE, moves 6).
void CPlayerPed::SetFightingStyle(uint8_t style) {
    if (Ped(this)) ScriptCommand(0x100ED070, GtaHandle(), static_cast<int>(style), 6);
}

// 0x100AD870: animation and particle effect (0x066A).
void CPlayerPed::StartPissing() {
    if (!Ped(this) || !IsPedRefValid(this) || F<int>(this, 0x2F2)) return;
    if (!PlayerNum(this)) ApplyAnimation("PISS_LOOP", "PAULNMAC", 4.0f, 1, 0, 0, 0, -1);
    int& fx = F<int>(this, 0x2BD);
    ScriptCommand(0x100ED0AC, "PETROLCAN", GtaHandle(), 0.0, 0.58, -0.08, 0.0, 0.01, 0.0, 1, &fx);
    ScriptCommand(0x100ED0C0, fx);
    F<int>(this, 0x2F2) = 1;
}

// 0x100AD950
void CPlayerPed::StopPissing() {
    if (!Ped(this) || !IsPedRefValid(this) || !F<int>(this, 0x2F2)) return;
    int& fx = F<int>(this, 0x2BD);
    if (fx) {
        ScriptCommand(0x100ED098, fx);
        fx = 0;
    }
    MATRIX4X4 m;
    GetMatrix(&m);
    Teleport(m.pos.X, m.pos.Y, m.pos.Z);
    F<int>(this, 0x2F2) = 0;
}

// 0x100AD9D0
int CPlayerPed::IsPissing() { return F<int>(this, 0x2F2); }

void InjectPlayerPedActionsHooks() {
    RH_METHOD("CPlayerPed::Unk_100ACBB0",          0x100ACBB0, &CPlayerPed::Unk_100ACBB0);
    RH_METHOD("CPlayerPed::CreateParachuteObject", 0x100ACC40, &CPlayerPed::CreateParachuteObject);
    RH_METHOD("CPlayerPed::ProcessParachuteAnim",  0x100ACD90, &CPlayerPed::ProcessParachuteAnim);
    RH_METHOD("CPlayerPed::Unk_100ACFD0",          0x100ACFD0, &CPlayerPed::Unk_100ACFD0);
    RH_METHOD("CPlayerPed::Unk_100ACFF0",          0x100ACFF0, &CPlayerPed::Unk_100ACFF0);
    RH_METHOD("CPlayerPed::Unk_100AD020",          0x100AD020, &CPlayerPed::Unk_100AD020);
    RH_METHOD("CPlayerPed::GetAimZ",               0x100AD060, &CPlayerPed::GetAimZ);
    RH_METHOD("CPlayerPed::SetAimZ",               0x100AD0A0, &CPlayerPed::SetAimZ);
    RH_METHOD("CPlayerPed::Unk_100AD110",          0x100AD110, &CPlayerPed::Unk_100AD110);
    RH_METHOD("CPlayerPed::Unk_100AD120",          0x100AD120, &CPlayerPed::Unk_100AD120);
    RH_METHOD("CPlayerPed::Unk_100AD130",          0x100AD130, &CPlayerPed::Unk_100AD130);
    RH_METHOD("CPlayerPed::Unk_100AD150",          0x100AD150, &CPlayerPed::Unk_100AD150);
    RH_METHOD("CPlayerPed::Unk_100AD170",          0x100AD170, &CPlayerPed::Unk_100AD170);
    RH_METHOD("CPlayerPed::Unk_100AD1B0",          0x100AD1B0, &CPlayerPed::Unk_100AD1B0);
    RH_METHOD("CPlayerPed::StartDancing",          0x100AD240, &CPlayerPed::StartDancing);
    RH_METHOD("CPlayerPed::StopDancing",           0x100AD290, &CPlayerPed::StopDancing);
    RH_METHOD("CPlayerPed::IsDancing",             0x100AD2D0, &CPlayerPed::IsDancing);
    RH_METHOD("CPlayerPed::GetDanceMoveAnim",      0x100AD2E0, &CPlayerPed::GetDanceMoveAnim);
    RH_METHOD("CPlayerPed::Unk_100AD370",          0x100AD370, &CPlayerPed::Unk_100AD370);
    RH_METHOD("CPlayerPed::GetStuffType",          0x100AD400, &CPlayerPed::GetStuffType);
    RH_METHOD("CPlayerPed::Unk_100AD410",          0x100AD410, &CPlayerPed::Unk_100AD410);
    RH_METHOD("CPlayerPed::Unk_100AD560",          0x100AD560, &CPlayerPed::Unk_100AD560);
    RH_METHOD("CPlayerPed::GetDrunkLevel",         0x100AD710, &CPlayerPed::GetDrunkLevel);
    RH_METHOD("CPlayerPed::Unk_100AD720",          0x100AD720, &CPlayerPed::Unk_100AD720);
    RH_METHOD("CPlayerPed::Unk_100AD730",          0x100AD730, &CPlayerPed::Unk_100AD730);
    RH_METHOD("CPlayerPed::TaskFollow",            0x100AD740, &CPlayerPed::TaskFollow);
    RH_METHOD("CPlayerPed::Unk_100AD790",          0x100AD790, &CPlayerPed::Unk_100AD790);
    RH_METHOD("CPlayerPed::Unk_100AD7E0",          0x100AD7E0, &CPlayerPed::Unk_100AD7E0);
    RH_METHOD("CPlayerPed::IsUsingCellphone",      0x100AD810, &CPlayerPed::IsUsingCellphone);
    RH_METHOD("CPlayerPed::Unk_100AD820",          0x100AD820, &CPlayerPed::Unk_100AD820);
    RH_METHOD("CPlayerPed::SetFightingStyle",      0x100AD840, &CPlayerPed::SetFightingStyle);
    RH_METHOD("CPlayerPed::StartPissing",          0x100AD870, &CPlayerPed::StartPissing);
    RH_METHOD("CPlayerPed::StopPissing",           0x100AD950, &CPlayerPed::StopPissing);
    RH_METHOD("CPlayerPed::IsPissing",             0x100AD9D0, &CPlayerPed::IsPissing);
}
