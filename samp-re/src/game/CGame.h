// Wrappers around samp.dll's game layer (CGame / CCamera / CEntity / CPlayerPed / CVehicle).
// If we don't know what a function does, it is named after its address: Unk_<addr>.
// Special action names come from the SPECIAL_ACTION_* constants of the 0.3.7 protocol (they match
// the codes returned by CLocalPlayer::GetSpecialAction).
#pragma once
#include "../core/Base.h"
#include "GtaTypes.h"
#include "Functions.h"

#pragma pack(push, 1)
class CAudio {
public:
    int      m_nState;                        // +0x00
    uint8_t  m_bPlaying;                      // +0x04

    CAudio* Construct();   // 0x1009F860 (+0 = 0, +4 byte = 0; size 5)
    // 0x100A1B90: plays a sound at a point (GTA sound id, coordinates)
    void PlaySound(int soundId, float x, float y, float z);   // 0x100A1B90 (game/CGameWorld.cpp)
    void Unk_100A1AA0();        // 0x100A1AA0
    void StartRadio(int station) { samp::Thiscall<void>(0x100A1B10, this, station); }
    void StopRadio() { samp::Thiscall<void>(0x100A1B30, this); }
    float GetRadioVolume() { return samp::Thiscall<float>(0x100A1B50, this); }
    void StopOutdoorAmbienceTrack();           // 0x100A1B60
    void SetOutdoorAmbienceTrack(int sound);   // 0x100A1B70
    uint8_t Unk_100A1C70();     // 0x100A1C70

    // Implementations of the methods above that are called through their original addresses.
    void StartRadioImpl(int station);
    void StopRadioImpl();
    float GetRadioVolumeImpl();
};
#pragma pack(pop)
VALIDATE_SIZE(CAudio, 5);

class CEntity; class CObject;
// CCamera: wrapper around GTA's TheCamera (game/CCamera.cpp). ctor 0x1009F850, size 8.
#pragma pack(push, 1)
class CCamera {
public:
    CEntity* m_pAttachedTo;   // +0x00 [v] entity the camera is attached to (CObjectPool::Delete)
    float*   m_pMatrix;       // +0x04 [v] TheCamera's matrix (0xB6F99C)

    CCamera* Construct();                                                   // 0x1009F850
    void   Unk_1009CD30(int v);                                             // 0x1009CD30 (unused)
    void   GetMatrix(MATRIX4X4* m);                                         // 0x1009CD50
    void   SetMatrix(MATRIX4X4 m);                                          // 0x1009CDD0 (unused)
    void   Unk_1009CE50(uint8_t v);                                         // 0x1009CE50 (unused)
    void   Unk_1009CE60(float x, float y, float z);                         // 0x1009CE60 (unused)
    void InterpolatePosition(VECTOR* from, VECTOR* to, int time, uint8_t mode) {
        samp::Thiscall<void>(0x1009CE80, this, from, to, time, mode);
    }
    void InterpolateLookAt(VECTOR* from, VECTOR* to, int time, uint8_t mode) {
        samp::Thiscall<void>(0x1009CEF0, this, from, to, time, mode);
    }
    void AttachToEntity(CEntity* e) { samp::Thiscall<void>(0x1009CF50, this, e); }
    void   UpdateAttached();                                                // 0x1009CFA0
    double GetDistanceToLocalPed(VECTOR* p);                                // 0x1009CFF0
    void   Unk_1009D030();                                                  // 0x1009D030 give the camera back to the player
    void   SetPosition(float x, float y, float z, float rx, float ry, float rz); // 0x1009D070
    void   LookAt(float x, float y, float z, int style);                    // 0x1009D0D0
    void   Unk_1009D120();                                                  // 0x1009D120 camera behind the player

    // Implementations of the methods above that are called through their original addresses.
    void InterpolatePositionImpl(VECTOR* from, VECTOR* to, int time, uint8_t mode);
    void InterpolateLookAtImpl(VECTOR* from, VECTOR* to, int time, uint8_t mode);
    void AttachToEntityImpl(CEntity* e);
};
#pragma pack(pop)
VALIDATE_SIZE(CCamera, 8);

// Methods common to all CEntity objects (samp's peds, vehicles, objects).
#pragma pack(push, 1)
class CEntity {
public:
    uintptr_t     m_vtable;                   // +0x00
    PAD(_pad4, 0x3C);
    CPhysicalGta* m_pGtaEntity;               // +0x40
    int           m_nGtaHandle;               // +0x44 script handle

    // Implemented in game/CEntity.cpp (0x1009E400–0x1009F730).
    void GetMatrix(MATRIX4X4* m) { samp::Thiscall<void>(0x1009E400, this, m); }
    void     SetMatrix(MATRIX4X4 m);                        // 0x1009E4B0 (0x40 bytes on the stack)
    void     UpdateRwFrame();                               // 0x1009E570
    void     GetMoveSpeedVector(VECTOR* v);                 // 0x1009E5D0
    void SetMoveSpeedVector(VECTOR v) { samp::Thiscall<void>(0x1009E600, this, v); }
    void     GetTurnSpeedVector(VECTOR* v);                 // 0x1009E720
    void SetTurnSpeedVector(VECTOR v) { samp::Thiscall<void>(0x1009E750, this, v); }
    void     Unk_1009E780();                                // 0x1009E780 (unused)
    float    Unk_1009E7A0();                                // 0x1009E7A0 (unused)
    void     Unk_1009E7E0(VECTOR* out);                     // 0x1009E7E0 [~] center of the bounds, the point used for visibility checks
    void     Unk_1009E810(void* arg);                       // 0x1009E810 (unused)
    int      SetModelIndex(int model);                      // 0x1009E840 1 if the model had to be loaded
    CEntity* ScalarDelete(uint8_t flags);                  // 0x1009BB80 vtable[0] of the base CEntity (game/CActorPed.cpp)
    int GetModelIndex() { return samp::Thiscall<int>(0x1009E920, this); }
    void Teleport(float x, float y, float z) { samp::Thiscall<void>(0x1009E930, this, x, y, z); }   // (trains use an opcode)
    double   GetDistanceFromCamera();                       // 0x1009E9B0 (measured from the camera when in a vehicle or spectating)
    double GetDistanceFromLocalPlayerPed() { return samp::Thiscall<double>(0x1009EA80, this); }
    double   GetDistance2DFromCamera();                     // 0x1009EAE0 (unused)
    double GetDistanceFromPoint(float x, float y, float z) { return samp::Thiscall<double>(0x1009EBA0, this, x, y, z); }
    void     AddToWorld();                                  // 0x1009EBF0
    int      Unk_1009ECC0();                                // 0x1009ECC0 the entity is in the world
    void     RemoveFromWorld();                             // 0x1009ECF0
    int      EnforceWorldBoundries(float maxX, float minX, float maxY, float minY); // 0x1009ED10
    int      IsOutsideBounds(float maxX, float minX, float maxY, float minY);       // 0x1009EEB0
    void     SetUsesCollision(int v);                       // 0x1009EF20
    int      Unk_1009EF50();                                // 0x1009EF50 collision flag
    void     SetVisible(int v);                             // 0x1009EF70
    void     SetFlag40000(int v);                           // 0x1009EFB0 (unused)
    void     SetFlags80400();                               // 0x1009EFF0 (unused)
    void     SetFlag80000000();                             // 0x1009F010
    void     SetPhysicalFlag2000(int clear);                // 0x1009F030 (unused)
    void ClearPhysicalFlag8() { samp::Thiscall<void>(0x1009F070, this); }
    void     Unk_1009F080(int v);                           // 0x1009F080 (unused)
    int      Unk_1009F0C0();                                // 0x1009F0C0 (unused)
    void GetEulerRotation(float* x, float* y, float* z) { samp::Thiscall<void>(0x1009F1E0, this, x, y, z); }   // in degrees
    void     Unk_1009F250(float* a, float* b, float* c);    // 0x1009F250 (unused)
    void     Unk_1009F2C0(int a, int b, int c, int d, int e, int f); // 0x1009F2C0 (unused)
    void     Unk_1009F2F0(int v);                           // 0x1009F2F0 (unused)
    int      Unk_1009F320();                                // 0x1009F320 (unused)
    void*    GetRwObject();                                 // 0x1009F350
    void     DestroyRwObject();                             // 0x1009F410
    void     CreateRwObject();                              // 0x1009F4A0
    void     Unk_1009F4D0();                                // 0x1009F4D0 (unused)
    bool     Unk_1009F4F0(VECTOR* from, VECTOR* to, int v); // 0x1009F4F0 [~] tests a line segment against collision (copies 0x14 bytes at a time)
    bool     Unk_1009F5D0();                                // 0x1009F5D0 the entity is GTA's player ped
    void     Unk_1009F5F0(MATRIX4X4 m);                     // 0x1009F5F0 SetMatrix, removing the entity from the world and adding it back
    void     ApplyMoveSpeed();                              // 0x1009F650
    int      Unk_1009F6D0();                                // 0x1009F6D0 in the world and not moving
    uint32_t GtaHandle() { return m_nGtaHandle; }
    bool     IsGtaEntityValid() { return m_pGtaEntity && m_pGtaEntity->vtable != kPlaceableVtable; }

    // Implementations of the methods above that are called through their original addresses.
    void GetMatrixImpl(MATRIX4X4* m);
    void SetMoveSpeedVectorImpl(VECTOR v);
    void SetTurnSpeedVectorImpl(VECTOR v);
    int GetModelIndexImpl();
    void TeleportImpl(float x, float y, float z);
    double GetDistanceFromLocalPlayerPedImpl();
    double GetDistanceFromPointImpl(float x, float y, float z);
    void ClearPhysicalFlag8Impl();
    void GetEulerRotationImpl(float* x, float* y, float* z);
};
#pragma pack(pop)
VALIDATE_SIZE(CEntity, 0x48);

class CVehicle;
#pragma pack(push, 1)
class CPlayerPed : public CEntity {
public:
    int                m_bUsingCellphone;     // +0x48
    int                m_bAttachedObjectUsed[10];  // +0x4C
    AttachedObjectInfo m_attachedObjectInfo[10];  // +0x74
    CObject*           m_pAttachedObject[10];  // +0x27C
    CPedGta*           m_pPed;                // +0x2A4 [v]
    int                m_nUnk2A8;             // +0x2A8
    int                m_nUnk2AC;             // +0x2AC
    uint8_t            m_bytePlayerNumber;    // +0x2B0 [v] 0 = local player (used to pick the camera mode)
    PAD(_pad2B1, 0x8);
    int                m_nParachuteObject;    // +0x2B9 script handle
    int                m_nPissParticle;       // +0x2BD
    int                m_nStuffType;          // +0x2C1 1 beer, 2 cigarette, 3 wine, 4 sprunk
    int                m_nStuffObject;        // +0x2C5 script handle
    int                m_nDrunkLevel;         // +0x2C9
    int                m_nMarker;             // +0x2CD
    PAD(_pad2D1, 0x1);
    int                m_bDancing;            // +0x2D2
    int                m_nDanceStyle;         // +0x2D6 [v] 0..3 → SPECIAL_ACTION_DANCE1..4
    int                m_nDanceMove;          // +0x2DA
    int                m_bCuffed;             // +0x2DE
    int                m_bCarrying;           // +0x2E2
    int                m_bUsingGoggles;       // +0x2E6
    PAD(_pad2EA, 0x8);
    int                m_bPissing;            // +0x2F2
    uint8_t            m_bJumpDisabled;       // +0x2F6
    uint8_t            m_bCrouchDisabled;     // +0x2F7
    uint8_t            m_bSprintDisabled;     // +0x2F8
    CObject*           m_pAimMarker;          // +0x2F9
    BULLET_HIT_INFO    m_bulletHit;           // +0x2FD
    int                m_bHasBulletHit;       // +0x329

    uint16_t GetKeys(uint16_t* lr, uint16_t* ud);   // 0x100AED40
    uint8_t  GetSpecialKey();   // 0x100AB360 // [~] bits 6-7 of byteWeapon
    double   GetHealth();   // 0x100AB4C0
    double   GetArmour();   // 0x100AB500
    uint8_t GetCurrentWeapon() { return samp::Thiscall<uint8_t>(0x100AB3C0, this); }
    float*   GetCameraAim();   // 0x100AB390 // [~] 6 float: front, source
    CObject* GetAttachedObject(int slot) { return samp::Thiscall<CObject*>(0x10013330, this, slot); }
    float    GetAimZ();   // 0x100AD060
    CWeaponSlot* GetCurrentWeaponSlot();   // 0x100AB8B0
    CVehicleGta* GetGtaVehicle();   // 0x100AB770
    uint8_t  GetVehicleSeatID();   // 0x100AB970
    void*    GetTargetedEntity();   // 0x100AE6D0 [~]
    int      GetDrunkLevel();   // 0x100AD710 // [~] ID_STATS_UPDATE

    // Special action checks (CLocalPlayer::GetSpecialAction)
    int IsUsingJetpack();   // 0x100AC530 // → 2
    int IsDancing();   // 0x100AD2D0 // → 5..8
    int HasHandsUp();   // 0x100AC2D0 // → 10
    int IsUsingCellphone();   // 0x100AD810 // → 11
    int IsPissing();   // 0x100AD9D0 // → 68
    int IsDucking();   // 0x100ABE00 // → 1
    int IsEnteringVehicle();   // 0x100ABD40 // → 3
    int IsExitingVehicle();   // 0x100ABDB0 // → 4
    int GetStuffType();   // 0x100AD400 // 1 beer, 2 cigarette, 3 wine, 4 sprunk
    int IsCuffed() { return samp::Thiscall<int>(0x100AC660, this); }   // // → 24
    int IsCarrying() { return samp::Thiscall<int>(0x100AC5B0, this); }   // // → 25

    // GTA ped state (ePedState): 1 idle, 12 [~], 50 driving/in a vehicle, 54 dying, 55 dead.
    uint8_t GetPedState();   // 0x100AB5B0
    int  IsAPassenger();   // 0x100AB730
    void SetHealth(float h);   // 0x100AB4E0
    uint32_t GetAnimation();   // 0x100ADF00 [~] → m_dwAnimation
    void StopDancing();   // 0x100AD290
    void StopPissing();   // 0x100AD950
    // vtable slots of the original CPlayerPed (hiding and showing the ped in RC mode) [~]
    void VFunc04() { auto vt = *reinterpret_cast<uintptr_t**>(this); reinterpret_cast<void(__thiscall*)(CPlayerPed*)>(vt[1])(this); }
    void VFunc08() { auto vt = *reinterpret_cast<uintptr_t**>(this); reinterpret_cast<void(__thiscall*)(CPlayerPed*)>(vt[2])(this); }

    int   Unk_100AB580();   // 0x100AB580 // != 0 means treat as dead
    void  SetModelIndex(int model);   // 0x100AF6C0
    void  GiveWeapon(int weapon, int ammo);   // 0x100AEF00
    void  SetRotation(float rot);   // 0x100AB6D0 // [~]
    void  SetInitialState(VECTOR* pos, float rot);   // 0x100ABEC0 // [~]
    uint8_t GetDeathInfo(uint16_t* killerId);   // 0x100ABFC0 reason, killer
    void  Unk_100AB340();   // 0x100AB340
    void  Unk_100AB780();   // 0x100AB780
    void  Unk_100ACFF0();   // 0x100ACFF0
    void  Unk_100AD7E0(int v);   // 0x100AD7E0 // put the phone away
    void  Unk_100AD370();   // 0x100AD370 // drop the beer/cigarette
    int   Unk_100AD410();   // 0x100AD410
    void  Unk_100AD720(int v);   // 0x100AD720
    void  Unk_100AD560();   // 0x100AD560
    void  Unk_100AC860();   // 0x100AC860
    void  Unk_100AF820();   // 0x100AF820
    void  Unk_100AC690();   // 0x100AC690
    void  Unk_100AC600();   // 0x100AC600
    void  Unk_100ADC90();   // 0x100ADC90
    void  Unk_100AB880();   // 0x100AB880
    int   Unk_100AC700();   // 0x100AC700 // start a drive-by
    int   Unk_100AB8D0();   // 0x100AB8D0
    void  Unk_100AC7F0();   // 0x100AC7F0 // end the drive-by
    int   Unk_100AE5A0();   // 0x100AE5A0
    void  Unk_100B0220();   // 0x100B0220
    void  Unk_100AC670(int v);   // 0x100AC670 // take the handcuffs off

    int   Unk_100AB5E0();   // 0x100AB5E0 // [~] IsInVehicle
    void Unk_100ABCE0(float x, float y, float z) { samp::Thiscall<void>(0x100ABCE0, this, x, y, z); }
    void  Unk_1009E930(float x, float y, float z) { samp::Thiscall<void>(0x1009E930, this, x, y, z); }
    void  Unk_100ABF00(int v);   // 0x100ABF00
    void  Unk_1009EF20(int v)                     { SetUsesCollision(v); }   // CEntity 0x1009EF20
    void  Unk_1009EF70(int v)                     { SetVisible(v); }         // CEntity 0x1009EF70
    int   Unk_100ADAA0();   // 0x100ADAA0
    const char* Unk_100ADA50();   // 0x100ADA50
    void  Unk_100ADA70(const char* s);   // 0x100ADA70
    void  Unk_100ACAB0(int a, int b);   // 0x100ACAB0
    void  Unk_100AF740();   // 0x100AF740
    void Unk_100AB520(float v) { samp::Thiscall<void>(0x100AB520, this, v); }
    VECTOR* GetBonePosition(int bone, VECTOR* out); // 0x100ADBF0 [~] 8 is the head
    void  SetKeys(uint16_t keys, uint16_t lr, uint16_t ud);   // 0x100AEAB0
    void SetArmedWeapon(int weapon, int flag) { samp::Thiscall<void>(0x100AB7D0, this, weapon, flag); }
    void  SetCameraAim(float* aim);   // 0x100AB3A0 // 4 vectors: front, source, source, up
    void  SetAimZ(float z);   // 0x100AD0A0
    void  ProcessBulletData(void* hitInfo);   // 0x100AE9F0
    int   Unk_100AF1E0();   // 0x100AF1E0
    void PutInVehicleSeat(int vehRef, int seat) { samp::Thiscall<void>(0x100ABA00, this, vehRef, seat); }
    void  ForceTargetRotation(float rot);   // 0x100AB680 // [~]
    void  SetPedStateRaw(int state);   // 0x100AB5C0 // [~] 12 is sniper aim
    void  PlayAnimationById(uint32_t anim);   // 0x100ADF40 [~]
    void ApplyAnimation(const char* anim, const char* lib, float delta, int loop, int lockX, int lockY, int freeze, int time) {
        samp::Thiscall<void>(0x100AC9A0, this, anim, lib, delta, loop, lockX, lockY, freeze, time);
    }
    int   Unk_100AD1B0();   // 0x100AD1B0 // [~] carrying a box
    void  TaskFollow(const char* task, int a, int time, int b, VECTOR* pos, int c, float radius, int d, int e, int f);   // 0x100AD740
    void  StartDucking();   // 0x100ABE30
    void  StopDucking();   // 0x100ABE90
    void  StartJetpack();   // 0x100AC480
    void  StopJetpack();   // 0x100AC4D0
    void  HandsUp();   // 0x100AC280
    void  StartPissing();   // 0x100AD870
    void  GiveStuff(int type);   // 0x100AFA40
    void  SetCarrying(int v);   // 0x100AC5C0
    void  Unk_100ACBB0();   // 0x100ACBB0
    int   Unk_100AC7A0();   // 0x100AC7A0 // [~] doing a drive-by
    void  Unk_100ACB50();   // 0x100ACB50
    void  Unk_100AD9E0();   // 0x100AD9E0
    void  Unk_100AEEA0(uint16_t id);   // 0x100AEEA0
    void SetFightingStyle(uint8_t style) { samp::Thiscall<void>(0x100AD840, this, style); }
    void  StartDancing(int style);   // 0x100AD240
    void* GetContactEntity();   // 0x100AC180 // [~] what the ped is standing on (GTA)
    int   Unk_100AC400();   // 0x100AC400
    int   Unk_100AC380();   // 0x100AC380
    double GetDistanceToVehicle(CVehicle* v);   // 0x100AB910
    void  PutDirectlyInVehicle(int vehRef, int seat);   // 0x100ABB80
    void RemoveFromVehicle() { samp::Thiscall<void>(0x100ABC50, this); }   // // [~]
    // game/CPlayerPed.cpp (0x100AB1C0–0x100ABF00)
    CPlayerPed* Construct() { return samp::Thiscall<CPlayerPed*>(0x100AB1E0, this); }   // the local player's ped
    void*  Unk_100AB1C0();                           // 0x100AB1C0 (unused)
    void   Unk_100AB320();                           // 0x100AB320 (unused) refresh the GTA ped pointer
    int    GetVehicleRef();                          // 0x100AB400
    void   Unk_100AB420();                           // 0x100AB420 (unused)
    int    Unk_100AB450();                           // 0x100AB450 (unused)
    void Unk_100AB470(int a, int b, int c, int d, int e) { samp::Thiscall<void>(0x100AB470, this, a, b, c, d, e); }   // opcode 0x02AB
    uint32_t GetPedFlags() { return samp::Thiscall<uint32_t>(0x100AB540, this); }
    void SetPedFlags(uint32_t flags) { samp::Thiscall<void>(0x100AB560, this, flags); }
    float  GetRotation();                            // 0x100AB600 (unused) 0..360

    // game/CPlayerPedState.cpp (0x100AC230–0x100ACA70)
    float* Unk_100AC230();                           // 0x100AC230 field +0x24 of the current weapon's CWeaponInfo
    void   Unk_100AC330(int v);                      // 0x100AC330 (unused)
    int    Unk_100AC3C0();                           // 0x100AC3C0 (unused)
    int Unk_100AC440() { return samp::Thiscall<int>(0x100AC440, this); }
    int    Unk_100AC570();                           // 0x100AC570 (unused)
    int    Unk_100AC5A0();                           // 0x100AC5A0 (unused) always 0
    uint16_t GetCurrentWeaponAmmo();                 // 0x100AC8C0 (unused)
    CWeaponSlot* FindWeaponSlot(int type);           // 0x100AC900
    void   Unk_100AC940(const char* s);              // 0x100AC940 (unused) opcode 0x0245
    void   Unk_100AC970(int v);                      // 0x100AC970 (unused) opcode 0x03FE
    int    Unk_100ACA70(const char* s);              // 0x100ACA70 (unused) opcode 0x0611

    // game/CPlayerPedActions.cpp (0x100ACC40–0x100AD9D0)
    int    CreateParachuteObject();                  // 0x100ACC40
    void   ProcessParachuteAnim(const char* anim);   // 0x100ACD90
    int Unk_100ACFD0() { return samp::Thiscall<int>(0x100ACFD0, this); }
    void   Unk_100AD020(int weapon);                 // 0x100AD020 (unused)
    int    Unk_100AD110();                           // 0x100AD110 (unused)
    int    Unk_100AD120();                           // 0x100AD120 (unused)
    int    Unk_100AD130();                           // 0x100AD130 the model's animation type (5/22 is female)
    int    Unk_100AD150();                           // 0x100AD150 (unused)
    int    Unk_100AD170();                           // 0x100AD170 has an active task
    const char* GetDanceMoveAnim(int move);          // 0x100AD2E0
    void   Unk_100AD730(int a, int b, int c);        // 0x100AD730 (unused) empty
    void   Unk_100AD790();                           // 0x100AD790
    int    Unk_100AD820();                           // 0x100AD820 (unused)

    // game/CPlayerPedAnim.cpp (0x100AD9E0–0x100AE990)
    void Unk_100ADAF0(const char* s) { samp::Thiscall<void>(0x100ADAF0, this, s); }   // copies s to 0x1026B138 (GTA ped's +0x78C)
    void SetWeaponSkill(int skill, uint16_t level) { samp::Thiscall<void>(0x100ADBC0, this, skill, level); }
    VECTOR* GetTransformedBonePosition(int bone, VECTOR* out); // 0x100ADC40 (unused)
    void*  Unk_100ADCA0(int a, int b);               // 0x100ADCA0 (unused)
    void*  Unk_100ADCD0(int type, int group, int anim, float delta); // 0x100ADCD0 (unused)
    int    Unk_100ADD40();                           // 0x100ADD40 (unused)
    uint32_t EncodeAnimTask(void* task);             // 0x100ADD60
    uint32_t EncodeDefaultAnim();                    // 0x100ADE10
    void*  FindNamedAnimTask();                      // 0x100ADE50
    int    GetBoneNodeId(int bone);                  // 0x100AE0D0
    int    Unk_100AE100();                           // 0x100AE100 (unused)
    int    Unk_100AE150();                           // 0x100AE150 (unused)
    int    Unk_100AE1A0();                           // 0x100AE1A0 (unused)
    void   GetNodeMatrix(MATRIX4X4* out, int node);  // 0x100AE1F0
    void   SetNodeMatrix(MATRIX4X4* in, int node);   // 0x100AE280
    void*  GetFrameData(int i);                      // 0x100AE320
    void GetBoneMatrix(MATRIX4X4* out, int bone) { samp::Thiscall<void>(0x100AE380, this, out, bone); }
    void   SetBoneMatrix(MATRIX4X4* in, int bone);   // 0x100AE3C0
    void   UpdateRpHAnim();                          // 0x100AE400
    void   ApplyHandPose();                          // 0x100AE420
    void   Unk_100AE4D0();                           // 0x100AE4D0 (unused) debug
    void   RemoveAttachedObject(int slot);           // 0x100AE5C0
    int    IsAttachedSlotUsed(int slot);             // 0x100AE620
    void   Unk_100AE650(MATRIX4X4* out);             // 0x100AE650
    void   DrawNodeIds();                            // 0x100AE700 debug
    void   DrawBoneIds();                            // 0x100AE790 (unused) debug
    void   DrawFrameIds();                           // 0x100AE860 (unused) debug
    void   Unk_100AE960();                           // 0x100AE960 (unused)
    float  Unk_100AE990();                           // 0x100AE990 (unused)

    // game/CPlayerPedWeapons.cpp (0x100AE9F0–0x100AF820)
    void*  GetSniperTarget(VECTOR* out);            // 0x100AF000 (unused)
    int    GetWeaponFirePoint(int leftHand, VECTOR* bonePos, VECTOR* muzzle); // 0x100AF130
    void   GetAimTarget(VECTOR* firePoint, VECTOR* target); // 0x100AF3E0
    void   Unk_100AF5D0();                          // 0x100AF5D0
    void   Unk_100AF680();                          // 0x100AF680
    void   SetWeaponAmmo(uint8_t weapon, uint16_t ammo); // 0x100AF7F0

    // game/CPlayerPedAttachments.cpp (0x100AFA40–0x100B0A60)
    void   ProcessAttachedObjects();                // 0x100AFCF0
    void   Unk_100AFED0();                          // 0x100AFED0 finger pose
    void   SetAttachedObject(int slot, AttachedObjectInfo* info); // 0x100B0280
    CPlayerPed* ConstructRemote(uint8_t num, int skin, float x, float y, float z, float rot); // 0x100B0450 CPlayerPed::CPlayerPed
    void   Destroy();                               // 0x100B0710
    void*  GetAimEntity(VECTOR* out);               // 0x100B0850
    void   Unk_100B0900();                          // 0x100B0900 (unused)
    void   ProcessHandPoses();                      // 0x100B09E0
    void   Destruct();                              // 0x100B0A10 ~CPlayerPed
    CPlayerPed* ScalarDelete(uint8_t flags);        // 0x100B0B40 vtable[0]
    void   Unk_100B0A60();                          // 0x100B0A60 (unused)

    // Implementations of the methods above that are called through their original addresses.
    CObject* GetAttachedObjectImpl(int slot);
    CPlayerPed* ConstructImpl();
    uint8_t GetCurrentWeaponImpl();
    void Unk_100AB470Impl(int a, int b, int c, int d, int e);
    void Unk_100AB520Impl(float v);
    uint32_t GetPedFlagsImpl();
    void SetPedFlagsImpl(uint32_t flags);
    void SetArmedWeaponImpl(int weapon, int flag);
    void PutInVehicleSeatImpl(int vehRef, int seat);
    void RemoveFromVehicleImpl();
    void Unk_100ABCE0Impl(float x, float y, float z);
    int Unk_100AC440Impl();
    int IsCarryingImpl();
    int IsCuffedImpl();
    void ApplyAnimationImpl(const char* anim, const char* lib, float delta, int loop, int lockX, int lockY, int freeze, int time);
    int Unk_100ACFD0Impl();
    void SetFightingStyleImpl(uint8_t style);
    void Unk_100ADAF0Impl(const char* s);
    void SetWeaponSkillImpl(int skill, uint16_t level);
    void GetBoneMatrixImpl(MATRIX4X4* out, int bone);
};
#pragma pack(pop)
VALIDATE_SIZE(CPlayerPed, 0x32D);
VALIDATE_OFFSET(CPlayerPed, m_pPed, 0x2A4);
VALIDATE_OFFSET(CPlayerPed, m_bytePlayerNumber, 0x2B0);
VALIDATE_OFFSET(CPlayerPed, m_nDanceStyle, 0x2D6);

#pragma pack(push, 1)
class CVehicle : public CEntity {
public:
    CVehicle*    m_pTrailer;                  // +0x48
    CVehicleGta* m_pVehicle;                  // +0x4C [v]
    int          m_nEngineParam;              // +0x50 SetVehicleParamsEx; -1 = not set
    int          m_nLightsParam;              // +0x54
    int          m_bInvulnerable;             // +0x58
    int          m_nUnk5C;                    // +0x5C
    int          m_bDoorsLocked;              // +0x60
    uint8_t      m_bShowMarker;               // +0x64 [v] SetVehicleParamsForPlayer: objective
    int          m_bMarkerShown;              // +0x65 [v] the objective marker has been created
    uint32_t     m_dwDriverTimer;             // +0x69
    int          m_bDriverTimerStarted;       // +0x6D
    int          m_bInModShop;                  // +0x71
    int          m_bTrainEngineOn;            // +0x75 [~]
    uint8_t      m_byteColor1;                // +0x79
    uint8_t      m_byteColor2;                // +0x7A
    int          m_bColorChanged;             // +0x7B
    int          m_bUnk7F;                    // +0x7F [v] = 1 after SendUnoccupiedData
    int          m_nUnk83;                    // +0x83
    int          m_bKeepModelLoaded;          // +0x87
    int          m_bHasSiren;                 // +0x8B
    void*        m_pPlateTexture;             // +0x8F IDirect3DTexture9*
    char         m_szNumberPlate[33];         // +0x93
    int          m_nMarker;                   // +0xB4

    float     GetHealth();   // 0x100B6A10
    CVehicle* GetTrailer();   // 0x100B7400
    CVehicle* GetTractor();   // 0x100B7460
    void      SetTrailer(CVehicle* t);   // 0x100B73F0
    uint32_t  GetHydraThrusterAngle();   // 0x100B6E30 [~]
    float     GetTrainSpeed();   // 0x100B7050
    int       GetVehicleSubtype();   // 0x100B6B00 [~] 2 and 6 are bikes
    float     GetBikeLean();   // 0x100B7A10 [~]
    int       IsSirenOn();   // 0x100B6CD0
    int       GetLandingGearState();   // 0x100B6DA0
    int       Unk_100B6C10();   // 0x100B6C10 != 0 means send aim sync every frame
    int       Unk_100B7570();   // 0x100B7570 [~] RC vehicle
    // Used by CVehiclePool
    void SetColor(int c1, int c2) { samp::Thiscall<void>(0x100B6A50, this, c1, c2); }
    void SetHealth(float h) { samp::Thiscall<void>(0x100B6A30, this, h); }
    void UpdateDamageStatus(uint32_t panels, uint32_t doors, uint8_t lights) {
        samp::Thiscall<void>(0x100B7230, this, panels, doors, lights);
    }
    void SetTireDamageStatus(uint8_t tires) { samp::Thiscall<void>(0x100B70B0, this, tires); }
    void      LinkToInterior(int interior);   // 0x100B6800
    void SetDoorsLocked(int locked) { samp::Thiscall<void>(0x100B6FB0, this, locked); }
    void      Unk_100B7950();   // 0x100B7950 [~] drop the license plate and other resources before deleting
    void      Unk_100B7900();   // 0x100B7900 [~] license plate
    int Unk_100B6B60() { return samp::Thiscall<int>(0x100B6B60, this); }
    void      Unk_100B6900(int v);   // 0x100B6900
    int       Unk_100B6B20();   // 0x100B6B20 [~] the vehicle is destroyed (in water/upside down)
    int Unk_100B6BD0() { return samp::Thiscall<int>(0x100B6BD0, this); }   // [~] has a driver
    int       Unk_100B74E0();   // 0x100B74E0 [~] trailer
    int       Unk_100B6B90();   // 0x100B6B90
    int       Unk_100B7540();   // 0x100B7540 [~] towing vehicle
    void Unk_100B7380() { samp::Thiscall<void>(0x100B7380, this); }   // [~] attach
    void Unk_100B73A0() { samp::Thiscall<void>(0x100B73A0, this); }   // [~] detach
    int       Unk_100B78A0();   // 0x100B78A0 [~] the vehicle is in the world
    void      SetHydraThrusters(uint32_t v);   // 0x100B6E10
    void      SetBikeLean(float v);   // 0x100B7A40
    void SetSirenOn(uint8_t v) { samp::Thiscall<void>(0x100B6CB0, this, v); }
    void      SetLandingGearState(int v);   // 0x100B6D10 (dword: 1 gear down, 0 gear up)
    void      SetTrainSpeed(float v);   // 0x100B7070
    uint32_t  GetPanelDamageStatus();   // 0x100B72F0
    uint32_t  GetDoorDamageStatus();   // 0x100B7320
    uint8_t   GetLightDamageStatus();   // 0x100B7350
    uint8_t   GetTireDamageStatus();   // 0x100B71A0
    int       GetEngineState();   // 0x100B7980 [~] -1 means the server didn't set it
    int       Unk_100B6850();   // 0x100B6850 [~] has a driver, so the engine is on
    void      SetEngineState(int v);   // 0x100B81D0 [~]
    int GetLightsState() { return samp::Thiscall<int>(0x100B79A0, this); }   // [~]
    void      SetLightsState(int v);   // 0x100B75C0 [~]
    void      Unk_100B6AA0();   // 0x100B6AA0
    void      Unk_100B6E50();   // 0x100B6E50
    // game/CVehicle.cpp
    void      RefreshGtaVehicle();     // 0x100B6830 refresh m_pVehicle from the handle
    int       HasOccupants();          // 0x100B68A0
    void      SetPositionLocked(int v);   // 0x100B69A0 opcode 0x0519
    void      SetFlag428_20(int v);    // 0x100B69E0
    int       IsWrecked();             // 0x100B6B40 opcode 0x0119
    // game/CVehicleState.cpp
    void      SetHornFlags(uint8_t v);    // 0x100B6C40 +0x1F6/+0x514 (not for helicopters, planes and trains)
    void SetField45C(uint16_t v) { samp::Thiscall<void>(0x100B6CF0, this, v); }
    int       Unk_100B6E00();             // 0x100B6E00 always 0
    int       StartDriverTimer();         // 0x100B6FE0 +0x6D = 1, +0x69 = GetTickCount()
    void      SetField94C(float a, float b); // 0x100B7010 +0x94C/+0x950
    float     GetField94C();              // 0x100B7030
    float     GetField950();              // 0x100B7040
    // game/CVehicleTuning.cpp
    uint8_t   AreLightsOff();             // 0x100B7620 bit 3 of byte +0x4A8 (1 if there is no vehicle)
    void      EjectOccupants();           // 0x100B7650 opcode 0x0362 for the driver and passengers
    int AddComponent(uint16_t c) { return samp::Thiscall<int>(0x100B7730, this, c); }   // opcodes 0x06EA/0x06E9/0x06E7
    int RemoveComponent(uint16_t c) { return samp::Thiscall<int>(0x100B7810, this, c); }   // opcode 0x06E8
    void SetPaintjob(uint8_t p) { samp::Thiscall<void>(0x100B7850, this, p); }   // opcode 0x06ED
    void SetNumberPlate(const char* s) { samp::Thiscall<void>(0x100B78B0, this, s); }   // stored at +0x93 (0x20 characters)
    void SetZAngle(float a) { samp::Thiscall<void>(0x100B78D0, this, a); }   // opcode 0x0175
    void SetEngineParam(int v) { samp::Thiscall<void>(0x100B7970, this, v); }   // +0x50
    void SetLightsParam(int v) { samp::Thiscall<void>(0x100B7990, this, v); }   // +0x54
    void Unk_100B79B0(int component, int node, float state) { samp::Thiscall<void>(0x100B79B0, this, component, node, state); }   // CAutomobile 0x6A6AE0
    int       HasField8B();               // 0x100B7A90
    uint8_t   GetField488();              // 0x100B7AA0
    void Unk_100B7AD0(uint8_t v) { samp::Thiscall<void>(0x100B7AD0, this, v); }   // GTA 0x6D3080
    void Unk_100B7B00(uint8_t v) { samp::Thiscall<void>(0x100B7B00, this, v); }   // GTA 0x6D30B0
    // game/CVehicleCreate.cpp: creation and removal (vtable 0x100ED6E8: ScalarDelete, Add, Remove)
    CVehicle* Construct(int model, float x, float y, float z, float rotation, int keepModelLoaded, int siren) {
        return samp::Thiscall<CVehicle*>(0x100B7B30, this, model, x, y, z, rotation, keepModelLoaded, siren);
    }
    void      Destruct();                 // 0x100B8050
    void      Add();                      // 0x100B8170 virtual: into the world, together with the trailer
    void      Remove();                   // 0x100B81A0 virtual: out of the world, together with the trailer
    CVehicle* ScalarDelete(uint8_t flags);// 0x100B82B0

    // Implementations of the methods above that are called through their original addresses.
    void SetHealthImpl(float h);
    void SetColorImpl(int c1, int c2);
    int Unk_100B6B60Impl();
    int Unk_100B6BD0Impl();
    void SetSirenOnImpl(uint8_t v);
    void SetDoorsLockedImpl(int locked);
    void SetEngineParamImpl(int v);
    void SetLightsParamImpl(int v);
    void SetField45CImpl(uint16_t v);
    void SetTireDamageStatusImpl(uint8_t tires);
    void UpdateDamageStatusImpl(uint32_t panels, uint32_t doors, uint8_t lights);
    void Unk_100B7380Impl();
    void Unk_100B73A0Impl();
    int AddComponentImpl(uint16_t c);
    int RemoveComponentImpl(uint16_t c);
    void SetPaintjobImpl(uint8_t p);
    void SetNumberPlateImpl(const char* s);
    void SetZAngleImpl(float a);
    int GetLightsStateImpl();
    void Unk_100B79B0Impl(int component, int node, float state);
    void Unk_100B7AD0Impl(uint8_t v);
    void Unk_100B7B00Impl(uint8_t v);
    CVehicle* ConstructImpl(int model, float x, float y, float z, float rotation, int keepModelLoaded, int siren);
};
#pragma pack(pop)
VALIDATE_SIZE(CVehicle, 0xB8);
VALIDATE_OFFSET(CVehicle, m_pVehicle, 0x4C);
VALIDATE_OFFSET(CVehicle, m_bShowMarker, 0x64);
VALIDATE_OFFSET(CVehicle, m_bUnk7F, 0x7F);

#pragma pack(push, 1)
class CGame {
public:
    CAudio*  m_pAudio;                        // +0x00 [v] PlaySound when the class changes
    CCamera* m_pCamera;                       // +0x04 [v]
    CPlayerPed* m_pPlayerPed;                 // +0x08 ped of the local player
    VECTOR   m_raceCheckpointPos;                 // +0x0C
    VECTOR   m_raceCheckpointNext;                // +0x18
    float    m_fRaceCheckpointSize;               // +0x24
    uint8_t  m_byteRaceCheckpointType;            // +0x28
    int      m_bRaceCheckpointEnabled;            // +0x29 [v] cleared in CNetGame::ShutdownForRestart
    int      m_nRaceCheckpointMarker;             // +0x2D
    int      m_nRaceCheckpoint;                   // +0x31 script handle
    VECTOR   m_checkpointPos;             // +0x35
    VECTOR   m_checkpointSize;            // +0x41
    int      m_bCheckpointEnabled;        // +0x4D [v]
    int      m_nCheckpointMarker;         // +0x51
    int      m_nUnk55;                        // +0x55
    int      m_bHeadMove;                     // +0x59 /headmove
    int      m_nFpsLimit;                     // +0x5D
    int      m_nCursorMode;                   // +0x61
    int      m_nControlDelay;                 // +0x65 frames before control is given back
    int      m_bClockFrozen;                  // +0x69
    uint8_t  m_byteUnk6D;                     // +0x6D
    uint8_t  m_bVehicleModelLoaded[212];      // +0x6E by model - 400

    CPlayerPed* FindPlayerPed()            { return samp::Thiscall<CPlayerPed*>(0x10001010, this); }
    int  GetLocalMoney();                  // 0x100A0860 ID_STATS_UPDATE
    void SetWorldTime(int hour, int minute);  // 0x100A03A0
    void SetGravity(float g);              // 0x100A0CD0
    int  CreateRadarMarkerIcon(int type, float x, float y, float z, int color, int style);   // 0x100A0660
    void Unk_100A1170();       // 0x100A1170 preloads animations and models (game/CGameFrame.cpp)
    void Unk_100A17F0();       // 0x100A17F0 handles checkpoints (radar markers)
    int  Unk_100A0210();       // 0x100A0210
    void Unk_100A0500();       // 0x100A0500
    void Unk_100A0510(float x, float y);  // 0x100A0510 opcode 0x04E4: loads the world around a point
    uint8_t Unk_100A07B0();    // 0x100A07B0 current interior (opcode 0x077E)
    uint8_t Unk_1009F9E0();    // 0x1009F9E0 used ped slots (added to the send rate)
    void Unk_1009FFE0(int a, int b);  // 0x1009FFE0 control/cursor mode (0..4)
    void Unk_100A0430(int v);  // 0x100A0430 weather
    void Unk_100A1680(int v);  // 0x100A1680
    void Unk_100A1990();       // 0x100A1990 reset money to zero
    void Unk_100A0CF0(int v);  // 0x100A0CF0
    void Unk_100A0D30(int v);  // 0x100A0D30 on-screen clock
    void Unk_100A0DF0(int v);  // 0x100A0DF0 opcode 0x09BA
    // 0x100A0AC0: creates a GTA pickup. Returns the script handle; *gtaId is its index in GTA's pickup pool.
    int  CreatePickup(int model, int type, float x, float y, float z, int* gtaId);   // 0x100A0AC0
    // 0x100A0D10: draws a gang zone on the radar (zone: minX, maxY, maxX, minY).
    void DrawGangZone(float* zone, uint32_t color);   // 0x100A0D10
    int IsModelLoaded(int model) { return samp::Thiscall<int>(0x100A0260, this, model); }
    int  Unk_100A0220();             // 0x100A0220 peds can be created
    // 0x1009FA00: creates a player ped (skin, x, y, z, rotation, 1, isNPC).
    CPlayerPed* NewPlayer(int skin, float x, float y, float z, float rot, int a, int isNPC);   // 0x1009FA00
    void DisableMarker(int handle);         // 0x100A0790
    int  RemovePlayer(CPlayerPed* ped);     // 0x1009FB00
    void DisplayGameText(const char* text, int time, int style) { samp::Thiscall<void>(0x100A05D0, this, text, time, style); }
    // 0x1009FB40: creates a samp vehicle (model, x, y, z, rotation, siren).
    CVehicle* NewVehicle(int model, float x, float y, float z, float rot, uint8_t siren);   // 0x1009FB40

    // Implemented in game/CGame.cpp.
    CGame* Construct() { return samp::Thiscall<CGame*>(0x1009F870, this); }
    void   Unk_1009F950(float timeStep);                              // 0x1009F950 (unused)
    void   LimitFps(int elapsed, int fps);                            // 0x1009F980 sleeps to fill 1000/fps ms
    uint8_t FindFreePedSlot();                                        // 0x1009F9B0 (unused)
    void   Unk_1009FBD0(const char* name);                            // 0x1009FBD0 (unused)
    int    DeleteObject(CEntity* obj);                                // 0x1009FC00 (unused)
    CObject* NewObject(int model, float x, float y, float z, VECTOR rot, float drawDist, int a, int b) {
        return samp::Thiscall<CObject*>(0x1009FC20, this, model, x, y, z, rot, drawDist, a, b);
    }
    int    IsKeyPressed(int key);                                     // 0x1009FCD0 (unused)
    float FindGroundZForCoord(float x, float y, float z) { return samp::Thiscall<float>(0x1009FCF0, this, x, y, z); }
    void   ReleaseMouse();                                            // 0x1009FD30 DirectInput mouse
    void   AcquireMouse();                                            // 0x1009FD50 (unused)
    void   Unk_1009FDA0();                                            // 0x1009FDA0
    void   Unk_1009FDC0();                                            // 0x1009FDC0
    void   DisablePadInput();                                         // 0x1009FDD0 point the pad reads at zeros
    void   EnablePadInput();                                          // 0x1009FE20
    void   Unk_1009FE70();                                            // 0x1009FE70 patch at 0x53F417
    // game/CGameWorld.cpp
    void Unk_1009FEC0() { samp::Thiscall<void>(0x1009FEC0, this); }   // give control back (after Unk_1009FFE0)
    void Unk_100A0180() { samp::Thiscall<void>(0x100A0180, this); }   // checks the GTA version
    void Unk_100A01D0() { samp::Thiscall<void>(0x100A01D0, this); }
    void RequestModel(int model, int flags) { samp::Thiscall<void>(0x100A0230, this, model, flags); }   // opcode 0x0247
    void LoadRequestedModels() { samp::Thiscall<void>(0x100A0250, this); }   // opcode 0x038B
    void ReleaseModel(int model, bool deletable) { samp::Thiscall<void>(0x100A0290, this, model, deletable); }
    int    LoadModelNow(int model);           // 0x100A0320 (unused)
    void GetWorldTime(uint8_t* hour, uint8_t* minute) { samp::Thiscall<void>(0x100A03D0, this, hour, minute); }
    void   SetClockFrozen(int frozen);        // 0x100A03F0
    int    GetWeather();                      // 0x100A0450 (unused)
    uint8_t Unk_100A0460();                   // 0x100A0460 (unused)
    int    Unk_100A0480();                    // 0x100A0480 (unused)
    void   Unk_100A0490();                    // 0x100A0490 (unused)
    void Unk_100A04A0(int v) { samp::Thiscall<void>(0x100A04A0, this, v); }
    void   Unk_100A04D0();                    // 0x100A04D0
    void   Unk_100A0540(const char* v);       // 0x100A0540 opcode 0x04ED
    int    Unk_100A0560(const char* v);       // 0x100A0560 opcode 0x04EE: the animation block is loaded
    void   Unk_100A0580(const char* v);       // 0x100A0580 (unused)
    void   Unk_100A05B0(int v);               // 0x100A05B0 (unused)
    void   Unk_100A0630();                    // 0x100A0630 (unused) remove the checkpoint
    void   Unk_100A07D0();                    // 0x100A07D0 (unused)
    void Unk_100A0840(int v) { samp::Thiscall<void>(0x100A0840, this, v); }   // opcode 0x0109
    int    CreateWeaponPickup(int model, int ammo, float x, float y, float z);   // 0x100A0BA0
    int    Unk_100A0C40();                    // 0x100A0C40
    void   Unk_100A0C80();                    // 0x100A0C80 (unused)
    CWeaponInfoGta* Unk_100A0CB0(int weapon, int skill); // 0x100A0CB0 GTA's CWeaponInfo::GetWeaponInfo
    void   Unk_100A0D00(int v);               // 0x100A0D00 (unused)
    void Unk_100A0E10(int v) { samp::Thiscall<void>(0x100A0E10, this, v); }
    void Unk_100A0E30() { samp::Thiscall<void>(0x100A0E30, this); }
    void   Unk_100A0E80(int v);               // 0x100A0E80 (unused)
    uint32_t GetStreamingMemUsed() { return samp::Thiscall<uint32_t>(0x100A0EA0, this); }
    uint32_t GetStreamingMemTotal() { return samp::Thiscall<uint32_t>(0x100A0EB0, this); }
    uint32_t GetLoadedVehicleModelCount() { return samp::Thiscall<uint32_t>(0x100A0EC0, this); }
    void Unk_100A1020(int v) { samp::Thiscall<void>(0x100A1020, this, v); }
    int    Unk_100A1040();                    // 0x100A1040 (unused)
    int GetRwObjectCount() { return samp::Thiscall<int>(0x100A1050, this); }
    void   Unk_100A1450(int v);               // 0x100A1450 (unused)
    void   Unk_100A1470(int v);               // 0x100A1470 (unused)
    int    Unk_100A1490();                    // 0x100A1490
    void Unk_100A14A0() { samp::Thiscall<void>(0x100A14A0, this); }
    void SetCheckpoint(VECTOR* pos, VECTOR* size) { samp::Thiscall<void>(0x100A16B0, this, pos, size); }
    void   CreateRaceCheckpoint();            // 0x100A1770
    void SetRaceCheckpoint(uint8_t type, VECTOR* pos, VECTOR* next, float size) {
        samp::Thiscall<void>(0x100A19D0, this, type, pos, next, size);
    }
    int    GetRadioStation();                 // 0x100A1AE0 (unused)
    // game/CGameFrame.cpp
    void PreloadVehicleModels(uint8_t* usage) { samp::Thiscall<void>(0x100A0EE0, this, usage); }   // the 80 most used models (sorts usage)
    void Unk_100A1060(int crime, VECTOR* pos, int inVehicle, int model, int color) {
        samp::Thiscall<void>(0x100A1060, this, crime, pos, inVehicle, model, color);
    }
    void   ProcessFrameLimiter();                  // 0x100A14E0 time step and FPS limit
    CCamera* GetCamera() { return samp::Thiscall<CCamera*>(0x10002D10, this); }

    // Implementations of the methods above that are called through their original addresses.
    CGame* ConstructImpl();
    CObject* NewObjectImpl(int model, float x, float y, float z, VECTOR rot, float drawDist, int a, int b);
    float FindGroundZForCoordImpl(float x, float y, float z);
    void Unk_1009FEC0Impl();
    void Unk_100A0180Impl();
    void Unk_100A01D0Impl();
    void RequestModelImpl(int model, int flags);
    void LoadRequestedModelsImpl();
    int IsModelLoadedImpl(int model);
    void ReleaseModelImpl(int model, bool deletable);
    void GetWorldTimeImpl(uint8_t* hour, uint8_t* minute);
    void Unk_100A04A0Impl(int v);
    void DisplayGameTextImpl(const char* text, int time, int style);
    void Unk_100A0840Impl(int v);
    void Unk_100A0E10Impl(int v);
    void Unk_100A0E30Impl();
    uint32_t GetStreamingMemUsedImpl();
    uint32_t GetStreamingMemTotalImpl();
    uint32_t GetLoadedVehicleModelCountImpl();
    void PreloadVehicleModelsImpl(uint8_t* usage);
    void Unk_100A1020Impl(int v);
    int GetRwObjectCountImpl();
    void Unk_100A1060Impl(int crime, VECTOR* pos, int inVehicle, int model, int color);
    void Unk_100A14A0Impl();
    void SetCheckpointImpl(VECTOR* pos, VECTOR* size);
    void SetRaceCheckpointImpl(uint8_t type, VECTOR* pos, VECTOR* next, float size);
};
#pragma pack(pop)
VALIDATE_OFFSET(CGame, m_pCamera, 0x04);
VALIDATE_OFFSET(CGame, m_bRaceCheckpointEnabled, 0x29);
VALIDATE_OFFSET(CGame, m_bCheckpointEnabled, 0x4D);

namespace game::orig {
// 0x100B1A80: runs a GTA SCM opcode (ScriptCommand(&cmd, ...)).
template <typename... Args> int ScriptCommand(uintptr_t cmdAddr, Args... a) {
    return samp::Cdecl<int>(0x100B1A80, reinterpret_cast<void*>(samp::VA(cmdAddr)), a...);
}
inline constexpr uintptr_t kCmd_DisableMarker = 0x100E5958; // SCRIPT_COMMAND { 0x0164, "i" }

// Game window HWND (a gta_sa.exe global, not relocated)
inline HWND GetGameWindow() { return *reinterpret_cast<HWND*>(0x00C97C1C); }
}
