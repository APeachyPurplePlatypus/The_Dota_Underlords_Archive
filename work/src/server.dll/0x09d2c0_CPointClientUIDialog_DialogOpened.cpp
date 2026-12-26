// src: RTTI .?AVCPointClientUIDialog@@ (guess: DialogOpened, paired with DialogClosed at server.dll:0x09d440)
#include "source2/network_entity_handle.h"
#include "source2/server_point_clientui_dialog.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CBaseEntity, m_fFlags)
NETWORK_HANDLE_CHANGER(CPointClientUIDialog, m_hActivator);

void OnEntityFlagsChanged(CBaseEntity* pEntity, uint32_t nOldFlags, uint32_t nNewFlags); // src: server.dll:0x3e5600

enum { FL_ATCONTROLS = 1 << 6 }; // public Source SDK const.h

// src: public Source SDK baseentity_shared.h AddFlag
inline void AddFlag(CBaseEntity* pEntity, uint32_t nFlagsToAdd) {
    uint32_t nOldFlags = pEntity->m_fFlags;
    SetNetworkVar<CBaseEntity_NetworkVar_m_fFlags>(pEntity->m_fFlags, nOldFlags | nFlagsToAdd);
    OnEntityFlagsChanged(pEntity, nOldFlags, pEntity->m_fFlags);
}

inline CEntityIdentity* LookupHandleIdentity(const CEntityHandle& hEntity) {
    if (hEntity.m_Index > 0xFFFFFFFDu) {
        return nullptr;
    }
    int nEntry = EntityHandleEntryIndex(hEntity);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nEntry / 512];
    if (!pChunk) {
        return nullptr;
    }
    CEntityIdentity* pIdentity = &pChunk[nEntry % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index) {
        return nullptr;
    }
    return pIdentity;
}

inline CBaseEntity* LookupHandleEntity(const CEntityHandle& hEntity) {
    CEntityIdentity* pIdentity = LookupHandleIdentity(hEntity);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

template <class Type, class Changer>
inline const CHandle<Type>& SetNetworkHandle(CBaseHandle& member, const CHandle<Type>& val) {
    if (LookupHandleEntity(member) != LookupHandleEntity(val)) {
        Changer::NetworkStateChanged(&member);
        member = val;
    }
    return reinterpret_cast<const CHandle<Type>&>(member);
}

// server.dll:0x09d2c0 (369 B)
void CPointClientUIDialog_DialogOpened(CPointClientUIDialog* pDialog, CBaseEntity* pActivator) {
    CHandle<CBaseEntity> hNew;
    SetHandlePartsFromEntity(hNew, pActivator);
    SetNetworkHandle<CBaseEntity, CPointClientUIDialog_NetworkVar_m_hActivator>(pDialog->m_hActivator, hNew);

    CBasePlayer* pPlayer = g_pGameRules->PlayerFromEntity(pActivator);
    if (pPlayer)
        AddFlag(pPlayer, FL_ATCONTROLS);
}
