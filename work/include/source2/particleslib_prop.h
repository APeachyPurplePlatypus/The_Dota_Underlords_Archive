#pragma once
// src: RTTI (.?AVCParticleProperty@@ in client.dll, .?AVCNewParticleEffect@@ in client.dll);
//      verified against client.dll:0xbc29c0 (ReplaceParticleEffectAttachment, 131 B, exact-refs),
//      client.dll:0xbc3e50 (CUtlVector<ParticleEffectList_t>::Remove, 232 B),
//      and client.dll:0xbc4730 (SetControlPointOffset, 190 B, exact-refs).
// Source 2 client entity particle property and control-point attachment list declarations.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "mathlib_types.h"
#include "particleslib.h"

// src: client.dll:0xbc29c0, 0xbc4730 (stride 0x58: m_nControlPoint +0x00, m_nAttachment +0x08,
//      m_matOffset +0x1c..+0x4c with col 3 at +0x28/+0x38/+0x48, m_pEntity +0x50)
struct ParticleControlPoint_t {
    int16_t m_nControlPoint;                                     // +0x00
    uint16_t m_nFlags;                                           // +0x02
    int32_t m_nAttachType;                                       // +0x04
    uint8_t m_nAttachment;                                       // +0x08
    uint8_t m_nAttachmentFlags;                                  // +0x09
    uint16_t m_nSubAttachment;                                   // +0x0a
    int32_t m_nParentControlPoint;                               // +0x0c
    Vector m_vControlPointPos;                                   // +0x10..+0x1c
    matrix3x4_t m_matOffset;                                     // +0x1c..+0x4c
    uint32_t m_hAttachmentHandle;                                // +0x4c
    void* m_pEntity;                                             // +0x50
};
static_assert(sizeof(ParticleControlPoint_t) == 0x58, "ParticleControlPoint_t size");
static_assert(offsetof(ParticleControlPoint_t, m_nControlPoint) == 0x00, "ParticleControlPoint_t::m_nControlPoint");
static_assert(offsetof(ParticleControlPoint_t, m_nAttachment) == 0x08, "ParticleControlPoint_t::m_nAttachment");
static_assert(offsetof(ParticleControlPoint_t, m_matOffset) == 0x1c, "ParticleControlPoint_t::m_matOffset");
static_assert(offsetof(ParticleControlPoint_t, m_pEntity) == 0x50, "ParticleControlPoint_t::m_pEntity");

struct ParticleControlPointVector_t {
    int32_t m_Size;
    CUtlDirectMemory<ParticleControlPoint_t, int32_t> m_Memory;

    ~ParticleControlPointVector_t() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(ParticleControlPointVector_t) == 0x18, "ParticleControlPointVector_t size");

// src: client.dll:0xbc3e50 (sizeof == 0x20: m_ControlPoints +0x00..+0x18, m_pParticleEffect +0x18)
struct ParticleEffectList_t {
    ParticleControlPointVector_t m_ControlPoints;                // +0x00..+0x18
    CNewParticleEffect* m_pParticleEffect;                       // +0x18

    ~ParticleEffectList_t() {
        if (m_pParticleEffect) {
            m_pParticleEffect->DecrementRefCount();
        }
    }
};
static_assert(sizeof(ParticleEffectList_t) == 0x20, "ParticleEffectList_t size");
static_assert(offsetof(ParticleEffectList_t, m_pParticleEffect) == 0x18, "ParticleEffectList_t::m_pParticleEffect");

struct ParticleEffectListVector_t {
    int32_t m_Size;
    CUtlDirectMemory<ParticleEffectList_t, int32_t> m_Memory;

    void ShiftElementsLeft(int nElem, int nNum = 1) { // public SDK tier1/utlvector.h CUtlVector::ShiftElementsLeft
        int nNumToMove = m_Size - nElem - nNum;
        if (nNumToMove > 0 && nNum > 0) {
            memmove(&m_Memory[nElem], &m_Memory[nElem + nNum],
                    static_cast<size_t>(nNumToMove) * sizeof(ParticleEffectList_t));
        }
    }
    void Remove(int nElem); // src: client.dll:0xbc3e50 (232 B)
};
static_assert(sizeof(ParticleEffectListVector_t) == 0x18, "ParticleEffectListVector_t size");

// src: client.dll:0xbc3d00 (CParticleProperty::m_pOwner vtable slot 2 at +0x10)
class IParticlePropertyOwner {
public:
    virtual void OnEffectAdded() = 0;                            // slot 0 (+0x00)
    virtual void OnEffectUpdated() = 0;                          // slot 1 (+0x08)
    virtual void OnEffectRemoved() = 0;                          // slot 2 (+0x10)
};

// src: client.dll:0xbc29c0, 0xbc38d0, 0xbc3e50, 0xbc4730, 0xbc48e0, 0xbc4a90
class CParticleProperty {
public:
    CNewParticleEffect* CreateInternal(
        CWeakHandle<InfoForResourceTypeIParticleSystemDefinition> hDef,
        int eAttachType,
        bool bAutoDestroy,
        int nAttachmentPoint,
        Vector vOriginOffset,
        void* pOwnerOverride); // src: client.dll:0xbc2a50
    CNewParticleEffect* Create(
        CWeakHandle<InfoForResourceTypeIParticleSystemDefinition> hDef,
        int eAttachType,
        bool bAutoDestroy,
        int nAttachmentPoint,
        Vector vOriginOffset,
        void* pOwnerOverride); // src: client.dll:0xbc38d0 (675 B)
    CNewParticleEffect* Create(
        const char* pszParticleName,
        int iAttachType,
        int iAttachmentPoint,
        int nFlags,
        Vector vecOriginOffset,
        void* pExtra); // src: client.dll:0xbc3600
    void AddControlPoint(
        CNewParticleEffect* pEffect,
        int iPoint,
        void* pEntity,
        int iAttachType,
        uint8_t nAttachment,
        int nParentPoint,
        Vector vecOriginOffset,
        void* pExtra,
        Vector vecAngleOffset); // src: client.dll:0xbc1e60
    void UpdateParticleEffect(CNewParticleEffect* pEffect, float flTimeDelta); // src: client.dll:0xbc3d80
    void ReplaceParticleEffectAttachment(void* pEntity, int nOldAttachment, int nNewAttachment);
    void SetControlPointOffset(CNewParticleEffect* pEffect, int nControlPoint, const Vector& vOffset);
    bool IsValidEffect(const CNewParticleEffect* pEffect); // src: client.dll:0xbc3cc0 (public SDK CParticleProperty::IsValidEffect)
    void RemoveControlPoint(CNewParticleEffect* pEffect, int nControlPoint); // src: client.dll:0xbc3f40 (public SDK)
    void StopEmission(CNewParticleEffect* pEffect = nullptr, bool bWakeOnStop = false, bool bDestroyAsleep = false,
                      bool bForceRemoveInstantly = false, bool bPlayEndCap = false); // src: client.dll:0xbc48e0 (422 B, 5ch)
    void StopEmissionAndDestroyImmediately(CNewParticleEffect* pEffect = nullptr);   // src: client.dll:0xbc4a90 (462 B, 5ch)
    void OnParticleSystemDestroyed(CNewParticleEffect* pEffect);                     // src: client.dll:0xbc3d00 (117 B)
    // public SDK names (public/particle_property.h)
    int GetParticleEffectIndex(CNewParticleEffect* pEffect) const {
        for (int i = 0; i < m_ParticleEffects.m_Size; ++i) {
            if (m_ParticleEffects.m_Memory.m_pMemory[i].m_pParticleEffect == pEffect) {
                return i;
            }
        }
        return -1;
    }
    int GetParticleEffectCount(); // src: client.dll:0x637d00
    CNewParticleEffect* GetParticleEffectFromIdx(int idx) { // expanded in client.dll:0x64dfa0
        if (idx >= m_ParticleEffects.m_Size) {
            return nullptr;
        }
        return m_ParticleEffects.m_Memory.m_pMemory[idx].m_pParticleEffect;
    }

    void* m_pOwnerEntity;                                        // +0x00
    IParticlePropertyOwner* m_pOwner;                            // +0x08
    ParticleEffectListVector_t m_ParticleEffects;                // +0x10..+0x28
};
static_assert(offsetof(CParticleProperty, m_pOwner) == 0x08, "CParticleProperty::m_pOwner");
static_assert(offsetof(CParticleProperty, m_ParticleEffects) == 0x10, "CParticleProperty::m_ParticleEffects");
