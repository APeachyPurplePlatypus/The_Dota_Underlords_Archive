#pragma once
// Standalone Source 2 client CParticleProperty Create and AddControlPoint declarations.
// src: RTTI (.?AVCParticleProperty@@ in client.dll);
//      verified against client.dll:0xbc3540 (CParticleProperty::Create, 183 B)
//      and client.dll:0xbc4520 (CParticleProperty::AddControlPoint, 203 B).
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`; reads particleslib_prop.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/particleslib_prop.h"

extern Vector g_vParticleCreateOrigin; // src: client.dll:0x111d0b0 (vec3_origin)

// src: client.dll:0xbc3592 (entity attachment resolver interface at CParticleProperty outer+0x08, vfn +0x68 LookupAttachment)
class IParticleAttachmentResolver {
public:
    virtual void OnEffectAdded() = 0;                            // slot 0  (+0x00)
    virtual void OnEffectUpdated() = 0;                          // slot 1  (+0x08)
    virtual void OnEffectRemoved() = 0;                          // slot 2  (+0x10)
    virtual void OnEffectStopped() = 0;                          // slot 3  (+0x18)
    virtual void OnEffectDestroyed() = 0;                        // slot 4  (+0x20)
    virtual void OnControlPointChanged() = 0;                    // slot 5  (+0x28)
    virtual void OnDormantChanged() = 0;                         // slot 6  (+0x30)
    virtual void OnRenderableChanged() = 0;                      // slot 7  (+0x38)
    virtual void OnBoundsChanged() = 0;                          // slot 8  (+0x40)
    virtual void OnOwnerChanged() = 0;                           // slot 9  (+0x48)
    virtual void OnAttachmentChanged() = 0;                      // slot 10 (+0x50)
    virtual void OnSimulate() = 0;                               // slot 11 (+0x58)
    virtual void OnPreRender() = 0;                              // slot 12 (+0x60)
    virtual uint8_t LookupAttachment(void* pModel, const char* pszAttachmentName, const char* pszParticleName) = 0; // slot 13 (+0x68)
};

// src: client.dll:0xbc3582 (outer context holding IParticleAttachmentResolver* at +0x08)
struct ParticlePropertyOuter_t {
    void* m_pOuterOwner;
    IParticleAttachmentResolver* m_pAttachmentResolver;
};

// src: client.dll:0xbc356c (m_pOwner vfn +0x00 returning model/skeleton handle)
class IParticlePropertyModelSource {
public:
    virtual void* GetModelData() = 0;
};

// src: client.dll:0xbc3540 (Create, 183 B), client.dll:0xbc4520 (AddControlPoint, 203 B)
class CParticlePropertyCreate : public CParticleProperty {
public:
    CNewParticleEffect* CreateFromAttachment(
        const char* pszParticleName, int iAttachType, uint8_t iAttachmentPoint,
        int nFlags, const Vector* pvOffset, void* pExtra); // src: client.dll:0xbc3600

    void AddControlPointByIndex(
        int nEffectIndex, int iPoint, void* pEntity, int iAttachType,
        uint8_t nAttachment, int nParentPoint, Vector vecOriginOffset, void* pExtra, Vector vecAngleOffset); // src: client.dll:0xbc4150

    int FindEffectIndex(const CNewParticleEffect* pEffect) const {
        for (int i = 0; i < m_ParticleEffects.m_Size; ++i) {
            if (m_ParticleEffects.m_Memory.m_pMemory[i].m_pParticleEffect == pEffect) {
                return i;
            }
        }
        return -1;
    }

    CNewParticleEffect* Create(
        const char* pszParticleName, int iAttachType, const char* pszAttachmentName); // src: client.dll:0xbc3540 (183 B)

    void AddControlPoint(
        CNewParticleEffect* pEffect, int iPoint, void* pEntity, int iAttachType,
        uint8_t nAttachment, int nParentPoint, Vector vecOriginOffset, void* pExtra, Vector vecAngleOffset); // src: client.dll:0xbc4520 (203 B)
};
