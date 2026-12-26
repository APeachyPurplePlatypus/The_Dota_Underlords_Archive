#pragma once
// src: public Source 2 SDK entity2/entityidentity.h CEntityIdentity::NameMatches, ClassMatches; written as functions because
//      CEntityIdentity (tier1_containers.h) is shared by every entity source. The bodies are recorded under other class names in
//      gcsdk_rr2_helpers_p22.h.
#include "source2/gameentitysystem.h" // CConcreteEntityList

bool IdentityNameMatches(const CEntityIdentity* pIdentity, const char* szNameOrWildcard);   // src: server.dll:0xb159c0, client.dll:0xa6ab50
bool IdentityClassMatches(const CEntityIdentity* pIdentity, const char* szClassOrWildcard); // src: server.dll:0xb152f0, client.dll:0xa6a4e0

// guess: name. A position in the list of active entities.
class CActiveEntityIterator {
public:
    CActiveEntityIterator() : m_pList(nullptr), m_pIdentity(nullptr) {}

    void First(const CConcreteEntityList* pList) {
        m_pList = pList;
        m_pIdentity = m_pList->m_pFirstActiveEntity;
    }
    void StartAfter(const CEntityInstance* pEntity) {
        m_pIdentity = pEntity->m_pEntity;
        Next();
    }
    operator bool() const { return m_pIdentity != nullptr; }
    CEntityInstance* Get() const {
        CEntityInstance* pInstance = nullptr;
        if (m_pIdentity)
            pInstance = reinterpret_cast<CEntityInstance*>(m_pIdentity->m_pInstance);
        return pInstance;
    }
    void Next() { m_pIdentity = m_pIdentity->m_pNext; }

private:
    const CConcreteEntityList* m_pList;
    CEntityIdentity* m_pIdentity;
};
