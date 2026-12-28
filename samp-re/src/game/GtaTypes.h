// Structures of gta_sa.exe 1.0 US and of RenderWare. Only the fields samp.dll uses are named.
#pragma once
#include "GameTypes.h"

#pragma pack(push, 1)
struct CPedGta;
struct CVehicleGta;

// RenderWare 3.6.
struct RwRaster {
    PAD(_pad0, 0xC);
    int      width;                           // +0x0C
    int      height;                          // +0x10
    int      depth;                           // +0x14
    PAD(_pad18, 0x1C);
    void*    d3dTexture;                      // +0x34 IDirect3DTexture9, belongs to the D3D9 driver
};

struct RwTexture {
    RwRaster* raster;                         // +0x00
    PAD(_pad4, 0xC);
    char      name[32];                       // +0x10
    PAD(_pad30, 0x20);
    int       filterAddressing;               // +0x50
};

struct RwFrame {
    PAD(_pad0, 0x10);
    MATRIX4X4 modelling;                      // +0x10
};

// The common part of atomics, clumps and cameras.
struct RwObject {
    uint8_t  type;                            // +0x00 1 = atomic, 2 = clump
    PAD(_pad1, 0x3);
    RwFrame* frame;                           // +0x04
};

struct RpMaterial {
    RwTexture* texture;                       // +0x00
    uint32_t   color;                         // +0x04
    PAD(_pad8, 0x4);
    float      ambient;                       // +0x0C
    float      specular;                      // +0x10
    float      diffuse;                       // +0x14
};

struct RpGeometry {
    PAD(_pad0, 0x8);
    uint32_t     flags;                       // +0x08 rpGEOMETRY*
    PAD(_padC, 0x14);
    RpMaterial** materials;                   // +0x20
    int          materialCount;               // +0x24
};

struct RpAtomic : RwObject {
    PAD(_pad8, 0x10);
    RpGeometry* geometry;                     // +0x18
    PAD(_pad1C, 0x1C);
    int         unk38;                        // +0x38
    PAD(_pad3C, 0x4);
    void*       clumpLink;                    // +0x40 list of the clump's atomics
    PAD(_pad44, 0x4);
    void*       renderCallback;               // +0x48
    PAD(_pad4C, 0x30);
    uint8_t     unk7C;                        // +0x7C
};

struct RpClump : RwObject {
    uint8_t* firstAtomicLink;                 // +0x08 RpAtomic::clumpLink
};

struct RwCamera : RwObject {
    PAD(_pad8, 0x58);
    RwRaster* frameBuffer;                    // +0x60
    RwRaster* zBuffer;                        // +0x64
};

// RwEngineInstance (0xC97B24).
struct RwGlobals {
    PAD(_pad0, 0x20);
    uintptr_t renderStateSet;                 // +0x20 RwRenderStateSet of the D3D9 device
};

// One frame in RtAnimInterpolator::frames.
struct RpHAnimFrame {
    PAD(_pad0, 0x10);
    VECTOR   translation;                     // +0x10
};

struct RtAnimInterpolator {
    PAD(_pad0, 0x24);
    int      frameSize;                       // +0x24
    PAD(_pad28, 0x24);
    uint8_t  frames[1];                       // +0x4C frameSize bytes for each node
};

struct RpHAnimHierarchy {
    int                 flags;                // +0x00
    int                 nodeCount;            // +0x04
    MATRIX4X4*          matrices;             // +0x08
    PAD(_padC, 0x14);
    RtAnimInterpolator* interpolator;         // +0x20
};

// Models.
struct CColModelGta {
    PAD(_pad0, 0x18);
    VECTOR   center;                          // +0x18
    float    radius;                          // +0x24
    PAD(_pad28, 0x4);
    void*    collisionData;                   // +0x2C
};

struct CModelInfoGta {
    uintptr_t     vtable;                     // +0x00
    PAD(_pad4, 0x4);
    uint16_t      refCount;                   // +0x08
    uint16_t      txd;                        // +0x0A
    PAD(_padC, 0x6);
    uint16_t      flags;                      // +0x12
    CColModelGta* colModel;                   // +0x14
    float         drawDistance;               // +0x18
    int           rwObject;                   // +0x1C
    PAD(_pad20, 0x58);
    void*         effects2d;                  // +0x78 set by samp for custom vehicle models
};

// Entities. An entity that is being destroyed has the CPlaceable vtable.
inline constexpr uintptr_t kPlaceableVtable = 0x863C40;

struct CPlaceableGta {
    uintptr_t  vtable;                        // +0x00
    VECTOR     position;                      // +0x04 used when there is no matrix
    float      heading;                       // +0x10
    MATRIX4X4* matrix;                        // +0x14
};

struct CEntityGta : CPlaceableGta {
    RwObject* rwObject;                       // +0x18
    uint32_t  flags;                          // +0x1C
    PAD(_pad20, 0x2);
    uint16_t  modelIndex;                     // +0x22
    PAD(_pad24, 0xB);
    uint8_t   areaCode;                       // +0x2F interior
    PAD(_pad30, 0x6);
    uint8_t   typeAndStatus;                  // +0x36 bits 0-2 type, bits 3-7 status
    PAD(_pad37, 0x1);
};
VALIDATE_SIZE(CEntityGta, 0x38);

struct CPhysicalGta : CEntityGta {
    PAD(_pad38, 0x8);
    uint32_t physicalFlags;                   // +0x40
    VECTOR   moveSpeed;                       // +0x44
    VECTOR   turnSpeed;                       // +0x50
    PAD(_pad5C, 0x58);
    void*    movingListNode;                  // +0xB4 not null while the entity is in the world
    PAD(_padB8, 0x80);
};
VALIDATE_SIZE(CPhysicalGta, 0x138);

// A weapon in one of the ped's slots (CWeapon).
struct CWeaponSlot {
    int      type;                            // +0x00
    int      state;                           // +0x04 2 = reloading
    int      ammoInClip;                      // +0x08
    int      totalAmmo;                       // +0x0C
    PAD(_pad10, 0xC);
};
VALIDATE_SIZE(CWeaponSlot, 0x1C);

// Animation data of one bone.
struct AnimBlendFrameGta {
    PAD(_pad0, 0x14);
    int      nodeId;                          // +0x14
};

// Indices in CPedIntelligenceGta::tasks.
enum ePedTask {
    TASK_PHYSICAL_RESPONSE, TASK_EVENT_RESPONSE_TEMP, TASK_EVENT_RESPONSE_NONTEMP, TASK_PRIMARY, TASK_DEFAULT,
    TASK_SECONDARY_ATTACK, TASK_SECONDARY_DUCK, TASK_SECONDARY_SAY, TASK_SECONDARY_FACIAL, TASK_SECONDARY_PARTIAL_ANIM, TASK_SECONDARY_IK
};

struct CPedIntelligenceGta {
    PAD(_pad0, 0x4);
    void*    tasks[11];                       // +0x04 ePedTask
};

struct CTaskNamedAnimGta {
    PAD(_pad0, 0x10);
    char     animation[24];                   // +0x10
    char     library[16];                     // +0x28
    float    blendDelta;                      // +0x38
    PAD(_pad3C, 0x4);
    int      time;                            // +0x40
    PAD(_pad44, 0x18);
    uint8_t  animFlags;                       // +0x5C
};

struct CWeaponInfoGta {
    PAD(_pad0, 0xC);
    int      modelId;                         // +0x0C
    PAD(_pad10, 0x14);
    VECTOR   fireOffset;                      // +0x24
};

struct CWantedGta {
    PAD(_pad0, 0x21C);
    uint8_t  policeScannerAudio;              // +0x21C an audio entity
};

struct CPlayerDataGta {
    CWantedGta* wanted;                       // +0x00
    PAD(_pad4, 0x48);
    int         unk4C;                        // +0x4C
    PAD(_pad50, 0x4);
    float       lookPitch;                    // +0x54
};

struct CPedGta : CPhysicalGta {
    PAD(_pad138, 0x15C);
    uint8_t              speechAudio;         // +0x294 an audio entity
    PAD(_pad295, 0x1D7);
    uint32_t             pedFlags;            // +0x46C 0x100 = in a vehicle
    PAD(_pad470, 0xC);
    CPedIntelligenceGta* intelligence;        // +0x47C
    CPlayerDataGta*      playerData;          // +0x480
    PAD(_pad484, 0x4);
    AnimBlendFrameGta*   bones[21];           // +0x488
    PAD(_pad4DC, 0x24);
    void*                goggles;             // +0x500 night or thermal vision
    PAD(_pad504, 0x2C);
    uint32_t             state;               // +0x530 ePedState
    PAD(_pad534, 0xC);
    float                health;              // +0x540
    PAD(_pad544, 0x4);
    float                armour;              // +0x548
    PAD(_pad54C, 0xC);
    float                currentRotation;     // +0x558
    float                aimingRotation;      // +0x55C
    PAD(_pad560, 0x8);
    int                  unk568;              // +0x568
    PAD(_pad56C, 0x18);
    int                  unk584;              // +0x584
    PAD(_pad588, 0x4);
    CVehicleGta*         vehicle;             // +0x58C
    PAD(_pad590, 0x8);
    int                  pedType;             // +0x598 0 = player
    PAD(_pad59C, 0x4);
    CWeaponSlot          weapons[13];         // +0x5A0
    PAD(_pad70C, 0xC);
    uint8_t              activeWeapon;        // +0x718 index in weapons
    PAD(_pad719, 0x14);
    uint8_t              fightingStyle;       // +0x72D
    PAD(_pad72E, 0x2);
    void*                fire;                // +0x730
    PAD(_pad734, 0x2C);
    int                  lastDamageWeapon;    // +0x760
    CEntityGta*          lastDamageEntity;    // +0x764
    PAD(_pad768, 0x24);
    char*                unk78C;              // +0x78C
    PAD(_pad790, 0xC);
    CEntityGta*          targetedEntity;      // +0x79C
};
VALIDATE_OFFSET(CPedGta, weapons, 0x5A0);

struct CVehicleGta : CPhysicalGta {
    uint8_t      audio;                       // +0x138 the audio entity
    PAD(_pad139, 0xBD);
    uint8_t      hornSound;                   // +0x1F6
    PAD(_pad1F7, 0x231);
    uint8_t      flags1;                      // +0x428 0x10 = engine on, 0x40 = lights on
    PAD(_pad429, 0x4);
    uint8_t      flags6;                      // +0x42D 0x80 = siren on
    PAD(_pad42E, 0x6);
    uint8_t      primaryColor;                // +0x434
    uint8_t      secondaryColor;              // +0x435
    PAD(_pad436, 0x26);
    uint16_t     alarmState;                  // +0x45C
    PAD(_pad45E, 0x2);
    CPedGta*     driver;                      // +0x460
    CPedGta*     passengers[8];               // +0x464
    PAD(_pad484, 0x4);
    uint8_t      maxPassengers;               // +0x488
    PAD(_pad489, 0x7);
    void*        fire;                        // +0x490
    PAD(_pad494, 0x14);
    uint8_t      overrideLights;              // +0x4A8
    PAD(_pad4A9, 0x7);
    int          unk4B0;                      // +0x4B0
    PAD(_pad4B4, 0xC);
    float        health;                      // +0x4C0
    CVehicleGta* tractor;                     // +0x4C4
    CVehicleGta* trailer;                     // +0x4C8
    PAD(_pad4CC, 0x2C);
    int          doorLock;                    // +0x4F8 2 = locked
    PAD(_pad4FC, 0x18);
    uint8_t      horn;                        // +0x514
    PAD(_pad515, 0x8B);
};
VALIDATE_SIZE(CVehicleGta, 0x5A0);

// Also planes and helicopters.
struct CAutomobileGta : CVehicleGta {
    PAD(_pad5A0, 0x5);
    uint8_t  wheelDamage[4];                  // +0x5A5
    uint32_t doorDamage;                      // +0x5A9
    PAD(_pad5AD, 0x3);
    uint32_t lightDamage;                     // +0x5B0
    uint32_t panelDamage;                     // +0x5B4
    PAD(_pad5B8, 0x2B4);
    uint32_t thrusterAngle;                   // +0x86C Hydra: now and in the previous frame
    PAD(_pad870, 0xDC);
    float    turretRotation;                  // +0x94C
    float    turretPitch;                     // +0x950
    PAD(_pad954, 0x78);
    float    landingGear;                     // +0x9CC
};

struct CBikeGta : CVehicleGta {
    PAD(_pad5A0, 0xA8);
    float    leanAngle;                       // +0x648
    float    targetLeanAngle;                 // +0x64C
    PAD(_pad650, 0xC);
    uint8_t  wheelDamage[2];                  // +0x65C
};

struct CTrainGta : CVehicleGta {
    PAD(_pad5A0, 0x4);
    float      speed;                         // +0x5A4
    PAD(_pad5A8, 0x2C);
    CTrainGta* nextCarriage;                  // +0x5D4
};

struct CCamGta {
    PAD(_pad0, 0x19C);
    VECTOR   source;                          // +0x19C camera position
};

// An object from an IPL file.
struct ObjectInstanceGta {
    VECTOR     position;                      // +0x00
    QUATERNION rotation;                      // +0x0C
    int        modelId;                       // +0x1C
};

struct CObjectGta : CPhysicalGta {
    PAD(_pad138, 0x64);
};
VALIDATE_SIZE(CObjectGta, 0x19C);

struct CAnimAssociationGta {
    PAD(_pad0, 0x10);
    int*     nodes;                           // +0x10
};

struct CRunningScriptGta {
    PAD(_pad0, 0x14);
    uintptr_t currentIP;                      // +0x14
    PAD(_pad18, 0x24);
    int       localVars[18];                  // +0x3C
    PAD(_pad84, 0x41);
    int       conditionResult;                // +0xC5
    PAD(_padC9, 0x17);
};
VALIDATE_SIZE(CRunningScriptGta, 0xE0);

struct CEntryExitGta {
    PAD(_pad0, 0x30);
    uint16_t flags;                           // +0x30
    PAD(_pad32, 0xA);
};

struct CPoolGta {
    void*    objects;                         // +0x00
    uint8_t* slots;                           // +0x04 bit 7 = free
    int      size;                            // +0x08
    int      firstFree;                       // +0x0C
};

// The pad.
struct CControllerState {
    int16_t  leftStickX;                      // +0x00
    int16_t  leftStickY;                      // +0x02
    int16_t  rightStickX;                     // +0x04
    int16_t  rightStickY;                     // +0x06
    int16_t  leftShoulder1;                   // +0x08
    int16_t  leftShoulder2;                   // +0x0A
    int16_t  rightShoulder1;                  // +0x0C
    int16_t  rightShoulder2;                  // +0x0E
    int16_t  dpadUp;                          // +0x10
    int16_t  dpadDown;                        // +0x12
    int16_t  dpadLeft;                        // +0x14
    int16_t  dpadRight;                       // +0x16
    int16_t  start;                           // +0x18
    int16_t  select;                          // +0x1A
    int16_t  square;                          // +0x1C
    int16_t  triangle;                        // +0x1E
    int16_t  cross;                           // +0x20
    int16_t  circle;                          // +0x22
    int16_t  leftStickButton;                 // +0x24
    int16_t  rightStickButton;                // +0x26
    int16_t  chatIndicated;                   // +0x28
    int16_t  pedWalk;                         // +0x2A
    int16_t  vehicleMouseLook;                // +0x2C
    int16_t  radioTrackSkip;                  // +0x2E
};
VALIDATE_SIZE(CControllerState, 0x30);

struct CPadGta {
    CControllerState now;                     // +0x00
    CControllerState previous;                // +0x30 the state in the previous frame
};
#pragma pack(pop)
