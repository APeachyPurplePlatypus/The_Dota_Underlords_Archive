// src: RTTI .?AVC_BaseCombatCharacter@@, .?AVIParticlePropertyOuter@@ (+0x40 of C_BaseEntity);
//      schema C_BaseCombatCharacter (m_waterWakeRunningParticleEffect +0xb48,
//      m_waterWakeWalkingParticleEffect +0xb68, m_waterIdleParticleEffect +0xb88);
//      str "particles/water_fx/water_trail_directional.vpcf",
//          "particles/water_fx/water_trail_directional_walk.vpcf",
//          "particles/water_fx/water_trail_idle.vpcf";
//      imp:tier0.dll!V_stricmp_fast
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include "source2/client_entities.h"
#include "source2/gameeventmanager.h"

struct WaterTrailOwner_t;

// src: guess - intrusive doubly-linked list node backing C_BaseCombatCharacter water-trail particle slots (client.dll:0x7c0e30)
struct WaterTrailNode_t {
    WaterTrailNode_t* m_pNext;   // +0x00
    WaterTrailNode_t* m_pPrev;   // +0x08
    WaterTrailOwner_t* m_pOwner; // +0x10
    uint64_t m_nReserved;        // +0x18

    void SetOwner(WaterTrailOwner_t* pOwner);
};

struct WaterTrailOwner_t {
    uint64_t m_nReserved;      // +0x00
    WaterTrailNode_t* m_pHead; // +0x08
};

void WaterTrailNode_t::SetOwner(WaterTrailOwner_t* pOwner) {
    if (m_pOwner == pOwner) {
        return;
    }
    if (m_pOwner) {
        if (m_pPrev) {
            m_pPrev->m_pNext = m_pNext;
            if (m_pNext) {
                m_pNext->m_pPrev = m_pPrev;
            }
        } else if (m_pOwner->m_pHead == this) {
            WaterTrailNode_t* pNext = m_pNext;
            m_pOwner->m_pHead = pNext;
            if (pNext) {
                pNext->m_pPrev = nullptr;
            }
        }
        m_pPrev = nullptr;
        m_pNext = nullptr;
    }
    m_pOwner = pOwner;
    if (pOwner) {
        m_pNext = pOwner->m_pHead;
        if (pOwner->m_pHead) {
            pOwner->m_pHead->m_pPrev = this;
        }
        m_pPrev = nullptr;
        pOwner->m_pHead = this;
    }
}

static inline bool FastStrEq(const char* a, const char* b) {
    return a == b || V_stricmp_fast(a, b) == 0;
}

class C_BaseCombatCharacter_WaterTrail : public C_BaseCombatCharacter {
public:
    void SetWaterTrailEffect(const char* pszEffectName, WaterTrailOwner_t* pOwner) {
        if (FastStrEq(pszEffectName, "particles/water_fx/water_trail_directional.vpcf")) {
            reinterpret_cast<WaterTrailNode_t*>(m_waterWakeRunningParticleEffect)->SetOwner(pOwner);
        } else if (FastStrEq(pszEffectName, "particles/water_fx/water_trail_directional_walk.vpcf")) {
            reinterpret_cast<WaterTrailNode_t*>(m_waterWakeWalkingParticleEffect)->SetOwner(pOwner);
        } else if (FastStrEq(pszEffectName, "particles/water_fx/water_trail_idle.vpcf")) {
            reinterpret_cast<WaterTrailNode_t*>(m_waterIdleParticleEffect)->SetOwner(pOwner);
        }
    }
};

// src: guess - IParticlePropertyOuter entry point for C_BaseCombatCharacter water-trail callback (client.dll:0x7c0e30, 259 B)
//      C_BaseCombatCharacter inherits IParticlePropertyOuter at +0x40 (CEntityInstance 0x38 + IPredictionCopyable 0x08).
void C_BaseCombatCharacter_SetWaterTrailEffect(IParticlePropertyOuter& outer, const char* pszEffectName, WaterTrailOwner_t* pOwner) {
    C_BaseCombatCharacter_WaterTrail* pRef = reinterpret_cast<C_BaseCombatCharacter_WaterTrail*>(alignof(C_BaseCombatCharacter_WaterTrail));
    const ptrdiff_t nOffset = reinterpret_cast<const uint8_t*>(static_cast<IParticlePropertyOuter*>(pRef)) -
                              reinterpret_cast<const uint8_t*>(pRef);
    C_BaseCombatCharacter_WaterTrail* pSelf =
        reinterpret_cast<C_BaseCombatCharacter_WaterTrail*>(reinterpret_cast<uint8_t*>(&outer) - nOffset);
    pSelf->SetWaterTrailEffect(pszEffectName, pOwner);
}
