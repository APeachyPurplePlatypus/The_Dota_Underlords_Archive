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
// CParticleCallbackBlockMemory and CParticleCallbackBlockVector are defined in particleslib.h.

// ---- 5) CNewParticleEffectBoundsUpdate::UpdateBounds (client.dll:0xbc6110, 153 B, 3ch, exact-refs) ----

// src: public/particles/particles.h (CParticleCollection bounds update slots 49..53 now directly on IParticleCollection)
class IParticleCollectionBoundsUpdate : public IParticleCollectionBounds {};

// src: client.dll:0xbc6110 (153 B, 3ch, exact-refs: 0xbc6110, 0xbc6141, 0xbc61a1)
class CNewParticleEffectBoundsUpdate : public CNewParticleEffect {
public:
    bool UpdateBounds(); // src: client.dll:0xbc6110 (153 B, 3ch, exact-refs)
};
static_assert(offsetof(CNewParticleEffectBoundsUpdate, m_pCollection) == 0x20, "CNewParticleEffectBoundsUpdate::m_pCollection");
static_assert(offsetof(CNewParticleEffectBoundsUpdate, m_vSortOrigin) == 0x40, "CNewParticleEffectBoundsUpdate::m_vSortOrigin");
