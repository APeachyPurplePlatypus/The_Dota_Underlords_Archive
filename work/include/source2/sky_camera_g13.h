#pragma once
// src: RTTI (.?AVCSkyCamera@@ in server.dll, .?AVC_SkyCamera@@ in client.dll);
//      schema (work/schemas/server.dll.json: CSkyCamera sizeof 1240 [4 fields];
//              work/schemas/client.dll.json: C_SkyCamera sizeof 1392 [4 fields]);
//      disasm server.dll:0x94c360 (125 B, ??_G), 0x94c580 (246 B, 3 ch, Spawn);
//             client.dll:0x894680 (143 B, ??_G);
//      reads frozen source2/server_entities.h & source2/client_entities.h read-only.
// Canonical Source 2 CSkyCamera & C_SkyCamera header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0x233d30, client.dll:0x238830

struct CSkyboxFogParams_t;

struct CSkyboxDirPrimaryVar {
    Vector m_Value;

    Vector& GetForModify() {
        CSkyboxFogParams_t* pOuter = static_cast<CSkyboxFogParams_t*>(
            static_cast<void*>(static_cast<char*>(static_cast<void*>(this)) - 8));
        NotifyOuter(pOuter);
        return m_Value;
    }
    static void NotifyOuter(CSkyboxFogParams_t* pOuter);
};

// Polymorphic view of schema fogparams_t (sizeof 0x60, 22 schema fields; frozen
// client_entities.h:384 defines fogparams_t with non-virtual void* m_pVTable).
struct CSkyboxFogParams_t {
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 0 (+0x00)

    CSkyboxDirPrimaryVar dirPrimary; // +0x08 (+0x468 in CSkyCamera)
    Color colorPrimary;              // +0x14
    Color colorSecondary;            // +0x18
    Color colorPrimaryLerpTo;        // +0x1c
    Color colorSecondaryLerpTo;      // +0x20
    float start;                     // +0x24
    float end;                       // +0x28
    float farz;                      // +0x2c
    float maxdensity;                // +0x30
    float exponent;                  // +0x34
    float HDRColorScale;             // +0x38
    float skyboxFogFactor;           // +0x3c
    float skyboxFogFactorLerpTo;     // +0x40
    float startLerpTo;               // +0x44
    float endLerpTo;                 // +0x48
    float maxdensityLerpTo;          // +0x4c
    float lerptime;                  // +0x50
    float duration;                  // +0x54
    bool enable;                     // +0x58
    bool blend;                      // +0x59
    bool m_bNoReflectionFog;         // +0x5a
    bool m_bPadding;                 // +0x5b
    uint32_t m_nFogAlign;            // +0x5c
};
static_assert(offsetof(CSkyboxFogParams_t, dirPrimary) == 0x08, "CSkyboxFogParams_t::dirPrimary");
static_assert(offsetof(CSkyboxFogParams_t, enable) == 0x58, "CSkyboxFogParams_t::enable");
static_assert(sizeof(CSkyboxFogParams_t) == 0x60, "CSkyboxFogParams_t size");

inline void CSkyboxDirPrimaryVar::NotifyOuter(CSkyboxFogParams_t* pOuter) {
    pOuter->NetworkStateChanged(8u, -1, ChangeAccessorFieldPathIndex_t(0xFFFFu));
}

// schema (work/schemas/{server,client}.dll.json: sky3dparams_t sizeof 136 [6 fields])
struct sky3dparams_t {
    virtual void v00();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1 (+0x08)

    int32_t scale;                              // +0x08
    Vector origin;                              // +0x0c
    bool bClip3DSkyBoxNearToWorldFar;           // +0x18
    float flClip3DSkyBoxNearToWorldFarOffset;   // +0x1c
    CSkyboxFogParams_t fog;                     // +0x20..+0x80 (+0x460..+0x4c0 in CSkyCamera)
    uint32_t m_nWorldGroupID;                   // +0x80 (+0x4c0 in CSkyCamera)
    uint32_t m_nSkyAlign;                       // +0x84
};
static_assert(offsetof(sky3dparams_t, fog) == 0x20, "sky3dparams_t::fog");
static_assert(offsetof(sky3dparams_t, m_nWorldGroupID) == 0x80, "sky3dparams_t::m_nWorldGroupID");
static_assert(sizeof(sky3dparams_t) == 0x88, "sky3dparams_t size");

extern void CalcWorldSpaceTransform(void* pSceneNode); // src: server.dll:0x0b49a0
extern void AngleVectorsSky(const QAngle* pAngles, Vector* pForward, Vector* pRight, Vector* pUp); // src: server.dll:0xb88db0

class CSkyCameraBase : public CBaseEntity {
public:
    ~CSkyCameraBase(); // src: server.dll:0x7d01c0
};

class CSkyCamera : public CSkyCameraBase {
public:
    CSkyCamera(); // server.dll:0x94c1d0
    ~CSkyCamera() override; // src: server.dll:0x94c360 (??_G, 125 B)
    void Spawn(const CEntityKeyValues* pKeyValues) override; // src: server.dll:0x94c3e0 (415 B)

    sky3dparams_t m_skyboxData;  // +0x440..+0x4c8
    uint32_t m_skyboxSlotToken;  // +0x4c8
    bool m_bUseAngles;           // +0x4cc
    CSkyCamera* m_pNext;         // +0x4d0

    void SpawnSkyCamera();       // src: server.dll:0x94c580 (246 B, 3 ch)
};
static_assert(offsetof(CSkyCamera, m_skyboxData) == 0x440, "CSkyCamera::m_skyboxData");
static_assert(offsetof(CSkyCamera, m_skyboxSlotToken) == 0x4c8, "CSkyCamera::m_skyboxSlotToken");
static_assert(offsetof(CSkyCamera, m_bUseAngles) == 0x4cc, "CSkyCamera::m_bUseAngles");
static_assert(offsetof(CSkyCamera, m_pNext) == 0x4d0, "CSkyCamera::m_pNext");
static_assert(sizeof(CSkyCamera) == 1240, "CSkyCamera size");

extern CSkyCamera* g_pServerSkyCameras; // src: server.dll:0x12baf98

class C_SkyCameraBase : public C_BaseEntity {
public:
    ~C_SkyCameraBase(); // src: client.dll:0x7c4ba0
};

class C_SkyCamera : public C_SkyCameraBase {
public:
    ~C_SkyCamera() override; // src: client.dll:0x894680 (??_G, 143 B)

    sky3dparams_t m_skyboxData;  // +0x4d8..+0x560
    uint32_t m_skyboxSlotToken;  // +0x560
    bool m_bUseAngles;           // +0x564
    C_SkyCamera* m_pNext;        // +0x568
};
static_assert(offsetof(C_SkyCamera, m_skyboxData) == 0x4d8, "C_SkyCamera::m_skyboxData");
static_assert(offsetof(C_SkyCamera, m_skyboxSlotToken) == 0x560, "C_SkyCamera::m_skyboxSlotToken");
static_assert(offsetof(C_SkyCamera, m_bUseAngles) == 0x564, "C_SkyCamera::m_bUseAngles");
static_assert(offsetof(C_SkyCamera, m_pNext) == 0x568, "C_SkyCamera::m_pNext");
static_assert(sizeof(C_SkyCamera) == 1392, "C_SkyCamera size");

extern C_SkyCamera* g_pClientSkyCameras; // src: client.dll:0x118ee88
