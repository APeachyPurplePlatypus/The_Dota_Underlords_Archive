#pragma once
// Standalone Source 2 client particleslib callback flush, color setter, and job updater destructor declarations.
// src: RTTI (.?AVCNewParticleEffect@@ in client.dll); public/particles/particles.h (CParticleCollection);
//      imp:tier0.dll!g_pMemAlloc;
//      verified against client.dll:0xbc5f90 (139 B), 0xbc6900 (48 B, exact-refs), 0xbca630 (126 B).
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`; reads particleslib.h & particleslib_bounds.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <functional>

#include "source2/particleslib.h"
#include "source2/particleslib_bounds.h"

// ---- 1) CNewParticleEffectCallbacks::FlushCallbacks (client.dll:0xbc5f90, 139 B) ----

// src: client.dll:0xbc5f90 (CUtlBlockVector<std::function<void()>> at CNewParticleEffect+0x98..+0xb0)
struct CParticleCallbackBlockVec {
    int32_t m_Size;
    std::function<void()>** m_pBlocks;
    int32_t m_nNumBlocks;
    uint32_t m_nMask : 27;
    uint32_t m_nShift : 5;

    void RemoveAll();

    std::function<void()>& Element(int i) {
        int nBlock = i >> m_nShift;
        int nIdx = i & static_cast<int>(m_nMask);
        return m_pBlocks[nBlock][nIdx];
    }
};
static_assert(sizeof(CParticleCallbackBlockVec) == 0x18, "CParticleCallbackBlockVec size");

// src: client.dll:0xbc5f90 (139 B, called by CParticleMgr::RemoveEffect at 0xbc8dc0; callback vector at +0x98)
class CParticleCallbackList {
public:
    void FlushCallbacks(); // src: client.dll:0xbc5f90 (139 B)

    // RULE-EXCEPTION: filler-member, opaque 0x98-byte CNewParticleEffect prefix unread by client.dll:0xbc5f90
    uint8_t m_aEffectPrefixOpaque[0x98];
    CParticleCallbackBlockVec m_Callbacks; // +0x98..+0xb0
};
static_assert(offsetof(CParticleCallbackList, m_Callbacks) == 0x98, "CParticleCallbackList::m_Callbacks offset");

// ---- 2) CParticleColorSet::ApplyColor (client.dll:0xbc6900, 48 B, exact-refs) ----

// src: public/particles/particles.h (CParticleCollection slots 49..56 extending IParticleCollectionBounds)
class IParticleCollectionColor : public IParticleCollectionBounds {
public:
    virtual void SetControlPointRadius(int nPoint, float flRadius) = 0;            // slot 49 (+0x188)
    virtual void SetControlPointVelocity(int nPoint, const float* pVel) = 0;       // slot 50 (+0x190)
    virtual void SetControlPointTime(int nPoint, float flTime) = 0;                // slot 51 (+0x198)
    virtual void SetControlPointFallback(int nPoint, int nFallback) = 0;           // slot 52 (+0x1a0)
    virtual void SetControlPointAlpha(int nPoint, float flAlpha) = 0;              // slot 53 (+0x1a8)
    virtual void SetControlPointScale(int nPoint, float flScale) = 0;              // slot 54 (+0x1b0)
    virtual void SetControlPointTint(int nPoint, const float* pTint) = 0;          // slot 55 (+0x1b8)
    virtual void SetColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a) = 0;         // slot 56 (+0x1c0)
};

// src: client.dll:0xbc6900 (48 B, exact-refs; color apply functor/command invoking IParticleCollectionColor::SetColor)
class CParticleColorSet {
public:
    virtual void Execute() = 0; // +0x00 (vtable pointer)

    void ApplyColor(); // src: client.dll:0xbc6900 (48 B, exact-refs)

    IParticleCollectionColor* m_pCollection; // +0x08
    uint8_t m_r;                             // +0x10
    uint8_t m_g;                             // +0x11
    uint8_t m_b;                             // +0x12
    uint8_t m_a;                             // +0x13
};
static_assert(offsetof(CParticleColorSet, m_pCollection) == 0x08, "CParticleColorSet::m_pCollection offset");
static_assert(offsetof(CParticleColorSet, m_r) == 0x10, "CParticleColorSet::m_r offset");

// ---- 3) CParticleJobUpdater::~CParticleJobUpdater (client.dll:0xbca630, 126 B) ----

// src: client.dll:0xbca630 (CUtlMemory external/read-only-flags check (m_nGrowSize & 0xc0000000) == 0)
struct CParticleJobUtlMemory {
    void* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CParticleJobUtlMemory() { Purge(); }
};
static_assert(sizeof(CParticleJobUtlMemory) == 0x10, "CParticleJobUtlMemory size");

// src: client.dll:0xbca630 (CUtlVector member at CParticleJobUpdater+0x50)
struct CParticleJobEffectVec {
    int m_Size;
    CParticleJobUtlMemory m_Memory;

    ~CParticleJobEffectVec() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CParticleJobEffectVec) == 0x18, "CParticleJobEffectVec size");

// src: client.dll:0xbca630 (0x40-byte embedded tree/mutex subobject at CParticleJobUpdater+0x10)
struct CParticleJobSubTree {
    // RULE-EXCEPTION: filler-member, opaque 0x40-byte embedded subobject destroyed externally at client.dll:0xbca630
    uint8_t m_aSubTreeOpaque[0x40];

    ~CParticleJobSubTree();
};
static_assert(sizeof(CParticleJobSubTree) == 0x40, "CParticleJobSubTree size");

// src: client.dll:0xbca630 (126 B, CParticleJobUpdater destructor)
class CParticleJobUpdater {
public:
    CParticleJobUpdater() = default;
    explicit CParticleJobUpdater(void* pArg); // src: client.dll:0xbca4b0
    ~CParticleJobUpdater(); // src: client.dll:0xbca630 (126 B)
    void Shutdown();        // src: client.dll:0xbca6c0

    // RULE-EXCEPTION: filler-member, opaque 0x10-byte prefix unread by destructor client.dll:0xbca630
    uint8_t m_aPrefixOpaque[0x10];
    CParticleJobSubTree m_Tree;      // +0x10..+0x50
    CParticleJobEffectVec m_Effects; // +0x50..+0x68
};
static_assert(offsetof(CParticleJobUpdater, m_Tree) == 0x10, "CParticleJobUpdater::m_Tree offset");
static_assert(offsetof(CParticleJobUpdater, m_Effects) == 0x50, "CParticleJobUpdater::m_Effects offset");
