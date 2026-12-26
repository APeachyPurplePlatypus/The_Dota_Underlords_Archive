// client.dll:0x81d2d0 (152 B)
// src: RTTI CSource2Client vtable client.dll:0xe82b28 slot 50; C_BaseEntity slot 63 (GetSoundToken); the sound token
//      manager global client.dll:0x10bd940. guess: the method and result struct names.
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_devtest_hierarchy.h"
#include "../../include/source2/gameentitysystem.h"

extern CGameEntitySystem* g_pActiveGameEntitySystem; // src: client.dll:0x118d6b0 guess: name

// Public SDK entitysystem.h GetEntityIdentity(CEntityIndex), with the shipped bounds.
inline CEntityIdentity* EntityIdentityAtIndex(const CConcreteEntityListView* pList, int32_t nEntIndex) {
    if (static_cast<uint32_t>(nEntIndex) > CBaseHandle::ENT_ENTRY_MASK - 1) {
        return nullptr;
    }
    int32_t nChunk = nEntIndex >> 9;
    if (static_cast<uint32_t>(nChunk) > 63) {
        return nullptr;
    }
    CEntityIdentity* pChunk = pList->m_pChunks[nChunk];
    if (!pChunk) {
        return nullptr;
    }
    CEntityIdentity* pIdentity = &pChunk[nEntIndex & 0x1ff];
    if (!pIdentity || static_cast<int32_t>(pIdentity->m_EHandle & CBaseHandle::ENT_ENTRY_MASK) != nEntIndex) {
        return nullptr;
    }
    return pIdentity;
}

inline C_BaseEntity* EntityInstanceFromIndex(int32_t nEntIndex) {
    if (!g_pActiveGameEntitySystem || nEntIndex < -1) {
        return nullptr;
    }
    const CConcreteEntityListView* pList = reinterpret_cast<const CConcreteEntityListView*>(&g_pActiveGameEntitySystem->m_EntityList);
    if (!EntityIdentityAtIndex(pList, nEntIndex)) {
        return nullptr;
    }
    return reinterpret_cast<C_BaseEntity*>(EntityIdentityAtIndex(pList, nEntIndex)->m_pInstance);
}

void CSource2Client::GetEntitySoundToken(EntitySoundToken_t* pOut, int32_t nEntIndex) {
    C_BaseEntity* pEntity = EntityInstanceFromIndex(nEntIndex);
    if (pEntity) {
        pOut->m_nToken = pEntity->GetSoundToken();
        if (pOut->m_nToken) {
            IHierarchySoundTokenMgr* pTokenMgr = &g_HierarchySoundTokenMgr;
            pOut->m_nState = pTokenMgr->GetTokenState(pOut->m_nToken);
        }
    }
}
