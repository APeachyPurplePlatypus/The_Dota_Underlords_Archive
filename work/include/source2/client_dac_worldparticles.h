#pragma once
// src: RTTI (.?AVCDACWorldParticleSystem@@, .?AVC_BaseModelEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json CDACWorldParticleSystem, sizeof 1864)
//      str "%s (%s) has no particle system name specified!\n" @ 0xe27b98,
//          "Attempted to find unknown particle system \"%s\"\n" @ 0xe8d3b8,
//          "setting.shaderquality" @ 0xd48340
// Canonical Source 2 CDACWorldParticleSystem header (reads client_entities.h read-only).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* pszPath);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

struct CDacWpResourceBinding {
    void* m_pData;               // +0x00
    const char* const* m_pName;  // +0x08 (points to ResourceNameInfo_t::m_ResourceNameSymbol)
    uint64_t m_nFlags;           // +0x10
    int32_t m_nRefCount;         // +0x18
};

class IDacWpResourceSystem {
public:
    virtual void v00(); virtual void v01();
    virtual void ReleaseResource(CDacWpResourceBinding* pBinding);                                // slot 2 (+0x10)
    virtual void v03();
    virtual void TrackRelease(CDacWpResourceBinding* pBinding, int32_t nKind, void* pHandleAddr); // slot 4 (+0x20)
};

extern IDacWpResourceSystem* g_pDacWpResourceSystem; // src: client.dll:0x111bc68

struct CDacWpStrongHandle {
    CDacWpResourceBinding* m_pBinding; // +0x00

    CDacWpStrongHandle() : m_pBinding(nullptr) {} // src: inline entity constructors (schema class ops client.dll:0x633960)
    ~CDacWpStrongHandle() {
        if (m_pBinding && g_pDacWpResourceSystem) {
            if ((m_pBinding->m_nFlags & 0x20u) != 0) {
                g_pDacWpResourceSystem->TrackRelease(m_pBinding, 2, &m_pBinding);
            }
            // volatile: lock dec refcount at client.dll:0x632c5c
            _InterlockedDecrement(static_cast<volatile long*>(static_cast<void*>(&m_pBinding->m_nRefCount)));
            if (g_pDacWpResourceSystem) {
                // volatile: atomic refcount load at client.dll:0x632c6c
                int32_t nRef = *static_cast<const volatile int32_t*>(static_cast<const void*>(&m_pBinding->m_nRefCount));
                if (nRef == 0) {
                    g_pDacWpResourceSystem->ReleaseResource(m_pBinding);
                }
            }
            m_pBinding = nullptr;
        }
    }
};
static_assert(sizeof(CDacWpStrongHandle) == 0x08, "CDacWpStrongHandle size");

struct CDacWpParticleList;

struct CDacWpParticleLink {
    CDacWpParticleLink* m_pNext;  // +0x00
    CDacWpParticleLink* m_pPrev;  // +0x08
    CDacWpParticleList* m_pOwner; // +0x10
    void* m_pExtra;               // +0x18

    // src: inline entity constructors in the schema class ops client.dll:0x633960 / 0x304440 (store order +8, +0, +0x10,
    //      then the address of the link itself at +0x18)
    CDacWpParticleLink() {
        m_pPrev = nullptr;
        m_pNext = nullptr;
        m_pOwner = nullptr;
        m_pExtra = this;
    }
    ~CDacWpParticleLink() { Reset(); }
    void Reset(); // src: guess - unlink a live effect handle (client.dll:0x1694eb)
};
static_assert(sizeof(CDacWpParticleLink) == 0x20, "CDacWpParticleLink size");

struct CDacWpParticleList {
    void* m_pReserved00;         // +0x00
    CDacWpParticleLink* m_pHead; // +0x08
};

inline void CDacWpParticleLink::Reset() {
    CDacWpParticleList* pOwner = m_pOwner;
    if (pOwner) {
        if (m_pPrev) {
            m_pPrev->m_pNext = m_pNext;
            if (m_pNext) {
                m_pNext->m_pPrev = m_pPrev;
            }
        } else if (pOwner->m_pHead == this) {
            CDacWpParticleLink* pNext = m_pNext;
            pOwner->m_pHead = pNext;
            if (pNext) {
                pNext->m_pPrev = nullptr;
            }
        }
        m_pPrev = nullptr;
        m_pNext = nullptr;
        m_pOwner = nullptr;
    }
}

class IDacWpResourcePrecacher {
public:
    virtual void v00(); virtual void v01();
    virtual void Precache(const char* pszName); // slot 2 (+0x10)
    virtual void v03(); virtual void v04();
    virtual bool IsComplete();                  // slot 5 (+0x28)
};

struct CDacWpEntitySystem {
    void* m_pReserved00;                            // +0x00
    IDacWpResourcePrecacher* m_pDefaultPrecacher;   // +0x08
};

struct CDacWpPrecacheContext {
    void* m_pKeyValues;                    // +0x00
    void* m_pReserved08;                   // +0x08
    IDacWpResourcePrecacher* m_pPrecacher; // +0x10
};

struct CDacWpVideoConfigKV {
    int32_t GetInt(const char* pszKey, int32_t nDefault); // src: client.dll:0xbfd8d0
};

class IDacWpMaterialSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual CDacWpVideoConfigKV* GetVideoConfig(); // slot 25 (+0xc8)
};

class CDACWorldParticleSystem;

struct CDacWpDynamicList {
    void Register(CDACWorldParticleSystem* pSys); // src: client.dll:0x633710
};

extern CDacWpEntitySystem* g_pDacWpEntitySystem;       // src: client.dll:0x111b040
extern IDacWpMaterialSystem* g_pDacWpMaterialSystem;   // src: client.dll:0x111bc18
extern CDacWpDynamicList g_DacWpDynamicSystems;        // src: client.dll:0x10ae898

extern void DacWpEntityInstance_Precache(CEntityInstance* pEnt, CDacWpPrecacheContext* pCtx); // src: client.dll:0xa68790
extern void DacWpEntityInstance_Spawn(CEntityInstance* pEnt, CEntityKeyValues* pKV);          // src: client.dll:0xa69540

class CDACWorldParticleSystem : public C_BaseModelEntity {
public:
    // inline constructor: schema class ops client.dll:0x633960 (store order)
    CDACWorldParticleSystem() {
        m_nType = -1;
        m_szEffectName = nullptr;
        m_szTargetName = nullptr;
        m_szControlPoint = nullptr;
        m_vModelScale.x = 1.0f;
        m_vModelScale.y = 1.0f;
        m_vModelScale.z = 1.0f;
        m_bDayTime = false;
        m_bNightTime = false;
        m_bShowInFow = false;
        m_hOverrideSequence = -1;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CDacWpParticleLink m_hParticleEffect; // +0x6e8..+0x708 (1768, span 32)
    int32_t m_nType;                      // +0x708 (1800)
    int32_t m_nAlign70C;                  // +0x70c
    const char* m_szEffectName;           // +0x710 (1808)
    const char* m_szTargetName;           // +0x718 (1816)
    const char* m_szControlPoint;         // +0x720 (1824)
    int32_t m_hOverrideSequence;          // +0x728 (1832; 32-bit store of -1 in the constructor)
    int32_t m_nAlign72C;                  // +0x72c
    CDacWpStrongHandle m_hOverrideModel;  // +0x730 (1840)
    Vector m_vModelScale;                 // +0x738..+0x744 (1848)
    bool m_bDayTime;                      // +0x744 (1860)
    bool m_bNightTime;                    // +0x745 (1861)
    bool m_bShowInFow;                    // +0x746 (1862)
    uint8_t m_nAlign747;                  // +0x747

    void StartParticleEffect(); // src: client.dll:0x633430

    ~CDACWorldParticleSystem() override;
    void UpdateOnRemove() override;
    void Precache(CDacWpPrecacheContext* pCtx);
    void OnSpawn(CEntityKeyValues* pKV);
};
static_assert(offsetof(CDACWorldParticleSystem, m_hParticleEffect) == 1768, "CDACWorldParticleSystem::m_hParticleEffect");
static_assert(offsetof(CDACWorldParticleSystem, m_nType) == 1800, "CDACWorldParticleSystem::m_nType");
static_assert(offsetof(CDACWorldParticleSystem, m_szEffectName) == 1808, "CDACWorldParticleSystem::m_szEffectName");
static_assert(offsetof(CDACWorldParticleSystem, m_hOverrideModel) == 1840, "CDACWorldParticleSystem::m_hOverrideModel");
static_assert(offsetof(CDACWorldParticleSystem, m_vModelScale) == 1848, "CDACWorldParticleSystem::m_vModelScale");
static_assert(offsetof(CDACWorldParticleSystem, m_bDayTime) == 1860, "CDACWorldParticleSystem::m_bDayTime");
static_assert(sizeof(CDACWorldParticleSystem) == 1864, "CDACWorldParticleSystem size");
