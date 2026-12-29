// src: public Source SDK game/server/sceneentity.cpp CSceneEntity::FindNamedEntityClosest (vtable slot 258 @ +0x810);
//      str "!activator", "Player", "!player", "!target1".."!target7";
//      imp:tier0.dll!V_stricmp_fast, imp:vstdlib.dll!RandomInt;
//      schema CSceneEntity::m_hActivator (+0x8c4), m_iszTarget1..m_iszTarget7 (+0x458..+0x488).
#include "source2/server_entities.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_local_player.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
extern "C" __declspec(dllimport) int32_t RandomInt(int32_t iMinVal, int32_t iMaxVal); // src: imp:vstdlib.dll!RandomInt

// src: public SDK CEntityHandle::GetEntryIndex (same lookup as CSceneEntity::FindCamera 0x942ca0)
inline int EntityHandleEntryIndex(const CBaseHandle& hEntity) {
    if (!hEntity.IsValid()) {
        return CBaseHandle::ENT_ENTRY_MASK;
    }
    return hEntity.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

inline CEntityIdentity* EntityListIdentity(const CConcreteEntityListView* pList, int nEntry) {
    CEntityIdentity* pChunk = pList->m_pChunks[nEntry / 512];
    if (!pChunk) {
        return nullptr;
    }
    return &pChunk[nEntry % 512];
}

inline CEntityIdentity* HandleIdentity(const CBaseHandle& hEntity) {
    if (hEntity.m_Index > 0xFFFFFFFDu) {
        return nullptr;
    }
    CEntityIdentity* pIdentity = EntityListIdentity(g_pEntityList, EntityHandleEntryIndex(hEntity));
    if (pIdentity && pIdentity->m_EHandle == hEntity.m_Index) {
        return pIdentity;
    }
    return nullptr;
}

inline CBaseEntity* HandleInstance(const CBaseHandle& hEntity) {
    CEntityIdentity* pIdentity = HandleIdentity(hEntity);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

// server.dll:0x942a20 (639 B, chained 0x942a20..0x942c9f)
CBaseEntity* CSceneEntity::FindNamedEntityClosest(const char* name, CBaseEntity* pActor, bool bBaseFlexOnly, bool bUseClear, const char* pszSecondary) {
    (void)bBaseFlexOnly;
    (void)bUseClear;
    (void)pszSecondary;

    if (!V_stricmp_fast(name, "!activator")) {
        return HandleInstance(m_hActivator);
    }

    if (!V_stricmp_fast(name, "Player") || !V_stricmp_fast(name, "!player")) {
        return (gpGlobals->m_nMaxClients == 1) ? WorldPlayerByIndex(1) : nullptr;
    }

    if (!V_stricmp_fast(name, "!target1")) {
        name = m_iszTarget1.String();
    } else if (!V_stricmp_fast(name, "!target2")) {
        name = m_iszTarget2.String();
    } else if (!V_stricmp_fast(name, "!target3")) {
        name = m_iszTarget3.String();
    } else if (!V_stricmp_fast(name, "!target4")) {
        name = m_iszTarget4.String();
    } else if (!V_stricmp_fast(name, "!target5")) {
        name = m_iszTarget5.String();
    } else if (!V_stricmp_fast(name, "!target6")) {
        name = m_iszTarget6.String();
    } else if (!V_stricmp_fast(name, "!target7")) {
        name = m_iszTarget7.String();
    }

    CBaseEntity* pEntity = nullptr;
    CBaseEntity* pBest = nullptr;
    for (int i = 0; i < 32; ++i) {
        CBaseEntity* pFound = FindEntityByName(pEntity, name, this, pActor);
        if (pFound) {
            if (RandomInt(0, i) == 0) {
                pBest = pFound;
            }
            pEntity = pFound;
        } else {
            pEntity = nullptr;
        }
    }
    (void)pBest;
    return nullptr;
}
