#pragma once
// src: schema (work/schemas/client.dll.json: C_DAC_Banner 0xcb0 [2 fields: m_bDirty, m_unTeamID]);
//      RTTI (.?AVC_DAC_Banner@@, .?AVC_DynamicProp@@ in client.dll)
// Canonical Source 2 C_DAC_Banner header (reads client_props.h & tier0_memalloc.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_props.h"
#include "tier0_memalloc.h"
#include "panorama/panel2d.h"
#include "tier1/utlvector.h"

template <typename T>
struct CBannerUtlMemory {
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    ~CBannerUtlMemory() { Purge(); }

    void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct CBannerUtlVector {
    int32_t m_Size;
    CBannerUtlMemory<T> m_Memory;

    CBannerUtlVector() noexcept : m_Size(0), m_Memory() {}
    ~CBannerUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }

    T* begin() { return m_Memory.m_pMemory; }
    T* end() { return m_Memory.m_pMemory + m_Size; }
    void RemoveAll() { m_Size = 0; }
};
static_assert(sizeof(CBannerUtlVector<int32_t>) == 0x18, "CBannerUtlVector size");

struct CBannerStateB28 {
    // src: guess - world panel state, client.dll:0x60a2d7
    void Update(bool dirty); // 0x076190
    void SetVisible(bool visible, bool force); // 0x076330
    uint8_t m_OpaqueData[0x78]; // RULE-EXCEPTION: filler-member, unresolved world panel prefix
    class CBasePanelSceneObject* m_pSceneObject;
    uint8_t m_OpaqueTail[0xb0]; // RULE-EXCEPTION: filler-member, unresolved world panel tail at +0xba8
};
static_assert(offsetof(CBannerStateB28, m_pSceneObject) == 0x78, "panel scene object");
static_assert(sizeof(CBannerStateB28) == 0x130, "CBannerStateB28 size");

struct CBannerStateC58 {
    // src: guess - material array and Panorama client handle at +0xc58 and +0xc70.
    CUtlVector<struct IMaterial*> m_Materials;
    panorama::CPanelPtr<class CDACBannerPanel> m_hPanel;
};
static_assert(sizeof(CBannerStateC58) == 0x20, "CBannerStateC58 size");

struct CBannerParticleMgr {
    void DestroyParticleEffect(int32_t nIndex, bool bImmediate); // src: client.dll:0x6e8610
};
extern CBannerParticleMgr* g_pBannerParticleMgr; // src: client.dll:0x10b2e88
extern int32_t g_nActiveBannerCount;             // src: client.dll:0x118c51c

struct CBannerGlobals {
    float realtime;
    uint32_t framecount;
    float absoluteframetime;
    float absoluteframestarttimestddev;
    float curtime;                // +0x10
    uint8_t m_OpaqueMid[0x14];    // +0x14..+0x28 // RULE-EXCEPTION: filler-member, opaque CGlobalVarsBase fields before callback (+0x28)
    void (*m_pfnAccessCheck)(int); // +0x28
    bool m_bInSimulation;         // +0x30
    bool m_bAllowCurtimeAccess;   // +0x31
};
static_assert(offsetof(CBannerGlobals, curtime) == 0x10, "CBannerGlobals::curtime");
static_assert(offsetof(CBannerGlobals, m_pfnAccessCheck) == 0x28, "CBannerGlobals::m_pfnAccessCheck");
static_assert(offsetof(CBannerGlobals, m_bInSimulation) == 0x30, "CBannerGlobals::m_bInSimulation");
extern CBannerGlobals* g_pBannerGlobals; // src: client.dll:0x105fa28

struct CBannerThinkSystem {
    void SetNextThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flTime); // src: client.dll:0x823c30
};
extern CBannerThinkSystem g_BannerThinkSystem; // src: client.dll:0x10bda30
extern void BannerDefaultThinkThunk();         // src: client.dll:0x08fbfc

// src: schema (work/schemas/client.dll.json C_DAC_Banner, sizeof 0xcb0, 2 fields)
//      RTTI: C_DAC_Banner : public C_DynamicProp
class C_DAC_Banner : public C_DynamicProp {
public:
    bool m_bDirty;                                 // +0xb18
    uint32_t m_unTeamID;                           // +0xb1c (schema span 404 B covers +0xb1c..+0xcb0)
    uint8_t m_nPlayerSlot;                         // +0xb20
    alignas(8) CBannerStateB28 m_StateB28;         // +0xb28..+0xc58
    CBannerStateC58 m_StateC58;                    // +0xc58..+0xc78
    const class CEconItemDefinition* m_pBannerItemDef;                        // +0xc78..+0xc80
    CBannerUtlVector<int32_t> m_vecParticlesB;     // +0xc80..+0xc98
    CBannerUtlVector<int32_t> m_vecParticlesA;     // +0xc98..+0xcb0

    void Precache(struct CEntityPrecacheContext* context); // src: guess - client.dll:0x608ac0
    void UpdateOnRemove();
    void ScheduleBannerThink();
    int32_t OnSceneObjectCreated(CSceneObject* object); // src: guess - client.dll:0x60a160
};
static_assert(offsetof(C_DAC_Banner, m_bDirty) == 0xb18, "C_DAC_Banner::m_bDirty");
static_assert(offsetof(C_DAC_Banner, m_unTeamID) == 0xb1c, "C_DAC_Banner::m_unTeamID");
static_assert(offsetof(C_DAC_Banner, m_StateB28) == 0xb28, "C_DAC_Banner::m_StateB28");
static_assert(offsetof(C_DAC_Banner, m_StateC58) == 0xc58, "C_DAC_Banner::m_StateC58");
static_assert(offsetof(C_DAC_Banner, m_vecParticlesB) == 0xc80, "C_DAC_Banner::m_vecParticlesB");
static_assert(offsetof(C_DAC_Banner, m_vecParticlesA) == 0xc98, "C_DAC_Banner::m_vecParticlesA");
static_assert(sizeof(C_DAC_Banner) == 0xcb0, "C_DAC_Banner size");
