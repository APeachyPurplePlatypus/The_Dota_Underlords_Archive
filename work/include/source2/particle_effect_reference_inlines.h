#pragma once
// src: public SDK tier1/utlobjectreference.h; the bodies of particle_effect_reference.h
#include "particle_effect_reference.h"
// Physics maps require the SDK constructors before particleslib selects the legacy tree.
#include "tier1/utlrbtree.h"
#include "particleslib.h"

inline void CUtlReference<CNewParticleEffect>::AddRef(CNewParticleEffect* pObject) {
    m_pObject = pObject;
    if (pObject)
        pObject->m_References.AddToHead(this);
}
inline void CUtlReference<CNewParticleEffect>::KillRef() {
    if (m_pObject) {
        m_pObject->m_References.RemoveNode(this);
        m_pObject = nullptr;
    }
}

inline CUtlReference<CNewParticleEffect>::CUtlReference() {
    m_pNext = m_pPrev = nullptr;
    m_pObject = nullptr;
    m_pSelf = this;
}
inline CUtlReference<CNewParticleEffect>::CUtlReference(CNewParticleEffect* pObject) {
    m_pNext = m_pPrev = nullptr;
    AddRef(pObject);
    m_pSelf = this;
}
inline CUtlReference<CNewParticleEffect>::CUtlReference(const CUtlReference& other) {
    m_pNext = m_pPrev = nullptr;
    m_pObject = nullptr;
    if (other.m_pObject)
        AddRef(other.m_pObject);
    m_pSelf = this;
}
inline CUtlReference<CNewParticleEffect>::~CUtlReference() { KillRef(); }

inline void CUtlReference<CNewParticleEffect>::Set(CNewParticleEffect* pObject) {
    if (m_pObject != pObject) {
        KillRef();
        AddRef(pObject);
    }
}
inline CUtlReference<CNewParticleEffect>& CUtlReference<CNewParticleEffect>::operator=(CNewParticleEffect* pObject) {
    Set(pObject);
    return *this;
}
