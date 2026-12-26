// src: RTTI .?AVCPointClientUIDialog@@ slot 215: the dialog closes for the player who used it.
#include "source2/network_entity_handle.h"
#include "source2/server_point_clientui_dialog.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CBaseEntity, m_fFlags)
NETWORK_HANDLE_CHANGER(CPointClientUIDialog, m_hActivator);

void OnEntityFlagsChanged(CBaseEntity* pEntity, uint32_t nOldFlags, uint32_t nNewFlags); // src: server.dll:0x3e5600

enum { FL_ATCONTROLS = 1 << 6 }; // public Source SDK const.h

// src: public Source SDK baseentity_shared.h RemoveFlag
inline void RemoveFlag(CBaseEntity* pEntity, uint32_t nFlagsToRemove) {
    uint32_t nOldFlags = pEntity->m_fFlags;
    SetNetworkVar<CBaseEntity_NetworkVar_m_fFlags>(pEntity->m_fFlags, nOldFlags & ~nFlagsToRemove);
    OnEntityFlagsChanged(pEntity, nOldFlags, pEntity->m_fFlags);
}

// server.dll:0x09d440 (256 B)
void CPointClientUIDialog::DialogClosed(CBaseEntity* pActivator) {
    typedef CNetworkEntityHandle<CBaseEntity, CPointClientUIDialog_NetworkVar_m_hActivator> ActivatorHandle;
    reinterpret_cast<ActivatorHandle&>(m_hActivator).Set(nullptr);

    CBasePlayer* pPlayer = g_pGameRules->PlayerFromEntity(pActivator);
    if (pPlayer)
        RemoveFlag(pPlayer, FL_ATCONTROLS);
}
