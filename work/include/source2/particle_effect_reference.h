#pragma once
// A reference to a particle effect, which is cleared when the effect goes away.
// src: str "CUtlBlockMemory<class CUtlReference<class CNewParticleEffect>,int>::ChangeSize" (client.dll:0x6353b0) with elements of 0x20
//      bytes; the pointer at +0x18 is the address of the reference itself (stored at client.dll:0x62160c and 0x65bd66).
// The member functions are those of the public SDK tier1/utlobjectreference.h. Include this before any use of the generic template.
// The bodies need the class of the effect: particle_effect_reference_inlines.h.
#include "tier1/utlobjectreference.h"

class CNewParticleEffect;

template <>
class CUtlReference<CNewParticleEffect> {
public:
    CUtlReference();
    CUtlReference(CNewParticleEffect* pObject);
    CUtlReference(const CUtlReference& other);
    ~CUtlReference();

    void Set(CNewParticleEffect* pObject);
    CUtlReference& operator=(CNewParticleEffect* pObject);

    CNewParticleEffect* GetObject() const { return m_pObject; }
    operator CNewParticleEffect*() const { return m_pObject; }
    CNewParticleEffect* operator->() const { return m_pObject; }

    CUtlReference* m_pNext;        // +0x00
    CUtlReference* m_pPrev;        // +0x08
    CNewParticleEffect* m_pObject; // +0x10
    CUtlReference* m_pSelf;        // +0x18 guess: name

private:
    void AddRef(CNewParticleEffect* pObject);
    void KillRef();
};
static_assert(sizeof(CUtlReference<CNewParticleEffect>) == 0x20, "CUtlReference<CNewParticleEffect> size");
