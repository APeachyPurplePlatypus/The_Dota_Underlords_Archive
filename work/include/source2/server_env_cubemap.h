#pragma once
// src: RTTI (.?AVCEnvCubemap@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvCubemap 0x580 [15 fields], base CBaseEntity 0x440);
//      str ("env_cubemap_box", "env_combined_light_probe_volume");
//      imp (tier0.dll!V_stricmp_fast);
//      reads server_entities.h read-only.
// Standalone Source 2 server CEnvCubemap header.

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

#include "server_entities.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
}
int Server_CubemapStrcmp(const char* s1, const char* s2);                 // src: server.dll:0xc1ecb0

struct CCubemapResourceBinding {
    uint64_t m_nField00;
    uint64_t m_nField08;
    uint32_t m_nFlags;       // +0x10
    uint32_t m_nField14;     // +0x14
    // volatile: interlocked reference count decremented/incremented by CStrongHandle assignment
    volatile long m_nRefCount; // +0x18
};
static_assert(offsetof(CCubemapResourceBinding, m_nFlags) == 0x10, "m_nFlags");
static_assert(offsetof(CCubemapResourceBinding, m_nRefCount) == 0x18, "m_nRefCount");

class ICubemapResourceSystem {
public:
    virtual void Rs0();
    virtual void Rs1();
    virtual void ReleaseResource(CCubemapResourceBinding* pBinding); // +0x10
    virtual void AddHandleRef(CCubemapResourceBinding* pBinding, int32_t nMode, CCubemapResourceBinding** ppHandle); // +0x18
    virtual void RemoveHandleRef(CCubemapResourceBinding* pBinding, int32_t nMode, CCubemapResourceBinding** ppHandle); // +0x20
};

extern ICubemapResourceSystem* g_pCubemapResourceSystem; // src: server.dll:0x1254368

struct CCubemapRuntimeProperties {
    uint64_t m_nPropHeader440;               // +0x440
    uint64_t m_nPropHeader448;               // +0x448
    CCubemapResourceBinding* m_pTexture;     // +0x450
    bool m_bCustomCubemapTexture;            // +0x458
    uint8_t m_nCustomPad459;                 // +0x459
    uint16_t m_nCustomPad45A;                // +0x45a
    float m_flInfluenceRadius;               // +0x45c
    Vector m_vBoxProjectMins;                // +0x460
    Vector m_vBoxProjectMaxs;                // +0x46c
    uint64_t m_LightGroups;                  // +0x478
    bool m_bMoveable;                        // +0x480
    uint8_t m_nMoveablePad481;               // +0x481
    uint16_t m_nMoveablePad482;              // +0x482
    int32_t m_nHandshake;                    // +0x484
    int32_t m_nEnvCubeMapArrayIndex;         // +0x488
    int32_t m_nIndoorOutdoorLevel;           // +0x48c
    int32_t m_nGgxCubemapBlurPassCount;      // +0x490
    float m_flEdgeFadeDist;                  // +0x494
    bool m_bStartDisabled;                   // +0x498
    bool m_bDefaultEnvMap;                   // +0x499
    uint16_t m_nFlagPad49A;                  // +0x49a
    int32_t m_nCubemapShapeType;             // +0x49c
    uint64_t m_nRuntime4A0;                  // +0x4a0
    uint64_t m_nRuntime4A8;                  // +0x4a8
    uint64_t m_nRuntime4B0;                  // +0x4b0
    uint64_t m_nRuntime4B8;                  // +0x4b8
    uint64_t m_nRuntime4C0;                  // +0x4c0
    uint64_t m_nRuntime4C8;                  // +0x4c8
    uint64_t m_nRuntime4D0;                  // +0x4d0
    uint64_t m_nRuntime4D8;                  // +0x4d8
    uint64_t m_nRuntime4E0;                  // +0x4e0
    uint64_t m_nRuntime4E8;                  // +0x4e8
    uint64_t m_nRuntime4F0;                  // +0x4f0
    uint64_t m_nRuntime4F8;                  // +0x4f8
    uint64_t m_nRuntime500;                  // +0x500
    uint64_t m_nRuntime508;                  // +0x508
    uint64_t m_nRuntime510;                  // +0x510
    uint64_t m_nRuntime518;                  // +0x518
};
static_assert(sizeof(CCubemapRuntimeProperties) == 0xe0, "CCubemapRuntimeProperties size");

// ---- CEnvCubemap (schema server.dll.json: sizeof 0x580, 15 fields, base CBaseEntity 0x440) ----
class CEnvCubemap : public CBaseEntity {
public:
    CEnvCubemap(); // server.dll:0x3b4400
    void Activate(int nActivateType) override; // slot 9; server.dll:0x3b46d0 (473 B)

    CCubemapRuntimeProperties m_Runtime;             // +0x440..+0x520
    CCubemapResourceBinding* m_hCubemapTexture;      // +0x520
    bool m_bCustomCubemapTexture;                    // +0x528
    uint8_t m_nCustomPad529;                         // +0x529
    uint16_t m_nCustomPad52A;                        // +0x52a
    float m_flInfluenceRadius;                       // +0x52c
    Vector m_vBoxProjectMins;                        // +0x530
    Vector m_vBoxProjectMaxs;                        // +0x53c
    uint64_t m_LightGroups;                          // +0x548
    bool m_bMoveable;                                // +0x550
    uint8_t m_nMoveablePad551;                       // +0x551
    uint16_t m_nMoveablePad552;                      // +0x552
    int32_t m_nHandshake;                            // +0x554
    int32_t m_nEnvCubeMapArrayIndex;                 // +0x558
    int32_t m_nIndoorOutdoorLevel;                   // +0x55c
    int32_t m_nGgxCubemapBlurAccumulationPassCount;  // +0x560
    float m_flEdgeFadeDist;                          // +0x564
    bool m_bStartDisabled;                           // +0x568
    bool m_bDefaultEnvMap;                           // +0x569
    uint16_t m_nDefaultPad56A;                       // +0x56a
    uint32_t m_nDefaultPad56C;                       // +0x56c
    uint64_t m_nDefaultPad570;                       // +0x570
    bool m_bEnabled;                                 // +0x578
    uint8_t m_nEnabledPad579;                        // +0x579
    uint16_t m_nEnabledPad57A;                       // +0x57a
    uint32_t m_nEnabledPad57C;                       // +0x57c
};
static_assert(offsetof(CEnvCubemap, m_hCubemapTexture) == 0x520, "CEnvCubemap::m_hCubemapTexture");
static_assert(offsetof(CEnvCubemap, m_bCustomCubemapTexture) == 0x528, "CEnvCubemap::m_bCustomCubemapTexture");
static_assert(offsetof(CEnvCubemap, m_flInfluenceRadius) == 0x52c, "CEnvCubemap::m_flInfluenceRadius");
static_assert(offsetof(CEnvCubemap, m_vBoxProjectMins) == 0x530, "CEnvCubemap::m_vBoxProjectMins");
static_assert(offsetof(CEnvCubemap, m_vBoxProjectMaxs) == 0x53c, "CEnvCubemap::m_vBoxProjectMaxs");
static_assert(offsetof(CEnvCubemap, m_LightGroups) == 0x548, "CEnvCubemap::m_LightGroups");
static_assert(offsetof(CEnvCubemap, m_bMoveable) == 0x550, "CEnvCubemap::m_bMoveable");
static_assert(offsetof(CEnvCubemap, m_nHandshake) == 0x554, "CEnvCubemap::m_nHandshake");
static_assert(offsetof(CEnvCubemap, m_nEnvCubeMapArrayIndex) == 0x558, "CEnvCubemap::m_nEnvCubeMapArrayIndex");
static_assert(offsetof(CEnvCubemap, m_nIndoorOutdoorLevel) == 0x55c, "CEnvCubemap::m_nIndoorOutdoorLevel");
static_assert(offsetof(CEnvCubemap, m_nGgxCubemapBlurAccumulationPassCount) == 0x560, "CEnvCubemap::m_nGgxCubemapBlurAccumulationPassCount");
static_assert(offsetof(CEnvCubemap, m_flEdgeFadeDist) == 0x564, "CEnvCubemap::m_flEdgeFadeDist");
static_assert(offsetof(CEnvCubemap, m_bStartDisabled) == 0x568, "CEnvCubemap::m_bStartDisabled");
static_assert(offsetof(CEnvCubemap, m_bDefaultEnvMap) == 0x569, "CEnvCubemap::m_bDefaultEnvMap");
static_assert(offsetof(CEnvCubemap, m_bEnabled) == 0x578, "CEnvCubemap::m_bEnabled");
static_assert(sizeof(CEnvCubemap) == 0x580, "CEnvCubemap size");
