#pragma once
// Standalone Source 2 client CNewParticleEffect bounds query declarations.
// src: RTTI (.?AVCNewParticleEffect@@ in client.dll); public/particles/particles.h (CParticleCollection);
//      verified against client.dll:0xbc5e80 (CNewParticleEffect::GetBounds, 224 B).
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`; reads particleslib.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "source2/particleslib.h"

// src: client.dll:0xbc5ea9 (component-wise Vector assignment from global vec3_origin)
struct ParticleBoundsVec3 {
    float x;
    float y;
    float z;

    ParticleBoundsVec3& operator=(const ParticleBoundsVec3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
static_assert(sizeof(ParticleBoundsVec3) == 12, "ParticleBoundsVec3 size");

extern ParticleBoundsVec3 g_vParticleVec3Origin; // src: client.dll:0x111d0b0 (vec3_origin)

// src: public/particles/particles.h (CParticleCollection bounds slots 35..48 extending IParticleCollection)
class IParticleCollectionBounds : public IParticleCollection {
public:
    virtual float GetNextSleepTime() = 0;                                          // slot 35 (+0x118) // src: client.dll:0xbc49ee (guess: name)
    virtual void SetControlPointModel(int nPoint, void* pModel) = 0;               // slot 36 (+0x120)
    virtual void SetControlPointHitbox(int nPoint, int nHitbox) = 0;               // slot 37 (+0x128)
    virtual void SetControlPointObject(int nPoint, void* pObject) = 0;             // slot 38 (+0x130)
    virtual void SetControlPointPosition(int nPoint, const ParticleBoundsVec3& v) = 0; // slot 39 (+0x138)
    virtual void SetControlPointForward(int nPoint, const ParticleBoundsVec3& v) = 0;  // slot 40 (+0x140)
    virtual void SetControlPointUp(int nPoint, const ParticleBoundsVec3& v) = 0;       // slot 41 (+0x148)
    virtual void SetControlPointRight(int nPoint, const ParticleBoundsVec3& v) = 0;    // slot 42 (+0x150)
    virtual void SetControlPointData(int nPoint, const void* pData) = 0;           // slot 43 (+0x158)
    virtual void GetControlPointPosition(int nPoint, ParticleBoundsVec3* pOut) const = 0; // slot 44 (+0x160)
    virtual void SetNeedsBBoxUpdate(bool bNeedsUpdate) = 0;                        // slot 45 (+0x168)
    virtual bool IsBoundsValid() const = 0;                                        // slot 46 (+0x170)
    virtual const ParticleBoundsVec3& GetBoundsMin() const = 0;                    // slot 47 (+0x178)
    virtual const ParticleBoundsVec3& GetBoundsMax() const = 0;                    // slot 48 (+0x180)
};

// src: client.dll:0xbc5e80 (CNewParticleEffect::GetBounds, 224 B)
class CNewParticleEffectBounds : public CNewParticleEffect {
public:
    void GetBounds(ParticleBoundsVec3& mins, ParticleBoundsVec3& maxs) const;
};
