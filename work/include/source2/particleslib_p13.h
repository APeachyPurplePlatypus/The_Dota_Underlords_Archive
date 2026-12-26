#pragma once
// Standalone Source 2 client particleslib multi-chunk property operations, callback block-vector purge,
// and bounds update declarations (Phase 13 Track B).
// src: RTTI (.?AVCParticleProperty@@, .?AVCNewParticleEffect@@ in client.dll);
//      imp:tier0.dll!g_pMemAlloc;
//      verified against client.dll:0xbc3de0 (97 B, 3ch), 0xbc4080 (200 B, 3ch),
//      0xbc4c60 (160 B, 3ch), 0xbc6020 (231 B, 3ch), 0xbc6110 (153 B, 3ch, exact-refs).
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`;
//                   reads particleslib.h, particleslib_bounds.h, particleslib_prop.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <functional>

#include "source2/particleslib.h"
#include "source2/particleslib_bounds.h"
#include "source2/particleslib_prop.h"

// ---- 1..3) CParticlePropertyOps (client.dll:0xbc3de0 97 B 3ch, 0xbc4080 200 B 3ch, 0xbc4c60 160 B 3ch) ----

// src: client.dll:0xbc3de0, 0xbc4080, 0xbc4c60 (helper methods on CNewParticleEffect)
class CNewParticleEffectOps : public CNewParticleEffect {
public:
    void IncrementRefCount();                                                 // src: client.dll:0xbc5760
    void SetDormantState(bool bDormant);                                      // src: client.dll:0xbc6530
    void StopEmissionFlags(bool bFlag0, bool bImmediate, bool bFlag2, bool bFlag3); // src: client.dll:0xbc6750
};
static_assert(offsetof(CNewParticleEffectOps, m_pSceneObject) == 0x58, "CNewParticleEffectOps::m_pSceneObject");

// src: client.dll:0xbc4080 (intrusive ref-counted CNewParticleEffect* assignment inside ParticleEffectList_t)
struct CNewParticleEffectSmartPtr {
    CNewParticleEffectOps* m_pObject;

    CNewParticleEffectSmartPtr& operator=(CNewParticleEffectOps* pNew) {
        if (pNew != m_pObject) {
            if (pNew) {
                pNew->IncrementRefCount();
            }
            if (m_pObject) {
                m_pObject->DecrementRefCount();
            }
            m_pObject = pNew;
        }
        return *this;
    }
};
static_assert(sizeof(CNewParticleEffectSmartPtr) == sizeof(CNewParticleEffect*), "CNewParticleEffectSmartPtr size");

// src: client.dll:0xbc3de0 (97 B, 3ch), 0xbc4080 (200 B, 3ch), 0xbc4c60 (160 B, 3ch)
class CParticlePropertyOps : public CParticleProperty {
public:
    void UpdateControlPoints(ParticleEffectList_t* pEntry, bool bFlag, int nControlPoint); // src: client.dll:0xbc5080

    void SetDormantAll(bool bDormant);                                            // src: client.dll:0xbc3de0 (97 B, 3ch)
    void ReplaceEffect(CNewParticleEffectOps* pOld, CNewParticleEffectOps* pNew); // src: client.dll:0xbc4080 (200 B, 3ch)
    void StopEffectsForEntity(void* pEntity, bool bImmediate);                    // src: client.dll:0xbc4c60 (160 B, 3ch)
};
static_assert(offsetof(CParticlePropertyOps, m_ParticleEffects) == 0x10, "CParticlePropertyOps::m_ParticleEffects");

// ---- 4) CParticleCallbackBlockVector::Purge (client.dll:0xbc6020, 231 B, 3ch) ----

// src: client.dll:0xbc6020 (CUtlBlockMemory<std::function<void()>> backing CNewParticleEffect callback vector)
struct CParticleCallbackBlockMemory {
    std::function<void()>** m_pBlocks;
    int32_t m_nNumBlocks;
    uint32_t m_nMask : 27;
    uint32_t m_nShift : 5;

    std::function<void()>& operator[](int i) {
        return m_pBlocks[i >> m_nShift][i & static_cast<int>(m_nMask)];
    }

    void Purge() {
        if (m_pBlocks) {
            for (int i = 0; i < m_nNumBlocks; ++i) {
                g_pMemAlloc->Free(m_pBlocks[i]);
            }
            m_nNumBlocks = 0;
            g_pMemAlloc->Free(m_pBlocks);
            m_pBlocks = nullptr;
        }
    }
};
static_assert(sizeof(CParticleCallbackBlockMemory) == 0x10, "CParticleCallbackBlockMemory size");

// src: client.dll:0xbc6020 (231 B, 3ch: 0xbc6020, 0xbc6042, 0xbc609a)
struct CParticleCallbackBlockVector {
    int32_t m_Size;
    CParticleCallbackBlockMemory m_Memory;

    void RemoveAll() {
        for (int i = m_Size; --i >= 0;) {
            m_Memory[i].~function();
        }
        m_Size = 0;
    }

    void Purge(); // src: client.dll:0xbc6020 (231 B, 3ch)
};
static_assert(sizeof(CParticleCallbackBlockVector) == 0x18, "CParticleCallbackBlockVector size");

// ---- 5) CNewParticleEffectBoundsUpdate::UpdateBounds (client.dll:0xbc6110, 153 B, 3ch, exact-refs) ----

// src: public/particles/particles.h (CParticleCollection bounds update slots 49..53 extending IParticleCollectionBounds)
class IParticleCollectionBoundsUpdate : public IParticleCollectionBounds {
public:
    virtual void SetBoundsRadius(float flRadius) = 0;                // slot 49 (+0x188)
    virtual void SetBoundsFallback(const Vector& vFallback) = 0;     // slot 50 (+0x190)
    virtual void SetBoundsMinValue(Vector vMin) = 0;                 // slot 51 (+0x198)
    virtual void SetBoundsMaxValue(Vector vMax) = 0;                 // slot 52 (+0x1a0)
    virtual void RecomputeBounds() = 0;                              // slot 53 (+0x1a8)
};

// src: client.dll:0xbc6110 (153 B, 3ch, exact-refs: 0xbc6110, 0xbc6141, 0xbc61a1)
class CNewParticleEffectBoundsUpdate : public CNewParticleEffect {
public:
    bool UpdateBounds(); // src: client.dll:0xbc6110 (153 B, 3ch, exact-refs)
};
static_assert(offsetof(CNewParticleEffectBoundsUpdate, m_pCollection) == 0x20, "CNewParticleEffectBoundsUpdate::m_pCollection");
static_assert(offsetof(CNewParticleEffectBoundsUpdate, m_vSortOrigin) == 0x40, "CNewParticleEffectBoundsUpdate::m_vSortOrigin");
