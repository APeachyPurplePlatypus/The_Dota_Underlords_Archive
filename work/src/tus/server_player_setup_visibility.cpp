// Visibility of the point cameras for one player.
// src: called only by CBasePlayer::SetupVisibility (server.dll:0x8df16c), which does not set the unused first argument.
// Link group server_player_setup_visibility: an object build loads rcx for that argument, the shipped code does not.
#include "source2/server_entities.h"
#include "source2/server_pvs_manager.h"
#include "source2/tier1/utlvector.h"
#include "source2/logic_measure_movement.h"
#include "source2/server_world_gamesystem.h"

extern ConVar vis_force; // src: server.dll:0x1289f10

// guess: name. Entities whose eye positions add to the visible set of every player that sees them; no writer in this build
static CUtlVector<CHandle<CBaseEntity>> s_VisibilityEntities; // server.dll:0x11f99a8

// guess: name; expanded in the function below. The loop is that of public Source SDK CServerNetworkProperty::IsInPVS
inline bool IsEntityInPVS(const CBaseEntity* pEntity, const vis_info_t* pVisInfo) {
    const uint32_t nFlags = pEntity->m_NetworkTransmitComponent.m_nTransmitFlags;
    const bool bAlwaysTransmit = (nFlags & 4) != 0;
    if (nFlags & 0x10) {
        const CNetworkTransmitComponent& transmit = pEntity->m_NetworkTransmitComponent;
        for (int i = transmit.m_nTransmitAreaCount; --i >= 0;) {
            if (pVisInfo->IsInPVS(transmit.m_aTransmitAreas[i]))
                return true;
        }
        return false;
    }
    return bAlwaysTransmit;
}

// server.dll:0x8ded70 (709 B). guess: name
void SetupVisibilityFromEntities(CBasePlayer*, uint32_t nWorldId, vis_info_t* pVisInfo) {
    CUtlVector<Vector> origins;
    for (int i = 0; i < s_VisibilityEntities.Count(); ++i) {
        CBaseEntity* pEntity = EntityFromHandle(s_VisibilityEntities[i]);
        if (!pEntity)
            continue;
        Vector vecOrigin = pEntity->EyePosition();
        if (IsEntityInPVS(pEntity, pVisInfo))
            origins.AddToTail(vecOrigin);
    }
    for (int i = 0; i < origins.Count(); ++i)
        g_pPVSManager->AddOriginToPVS(nWorldId, origins[i], pVisInfo);
}

// server.dll:0x8df0e0 (167 B), slot 388. src: public Source SDK player.cpp (csgo)
void CBasePlayer::SetupVisibility(CBaseEntity* pViewEntity, vis_info_t* pVisInfo) {
    Vector org;
    const uint32_t nWorldId = g_pWorldSpawnGroupMgr->GetDefaultSpawnGroupHandle();

    // If we have a view entity, we don't add the player's origin.
    if (!pViewEntity || vis_force.GetBool()) {
        org = EyePosition();
        g_pPVSManager->AddOriginToPVS(nWorldId, org, pVisInfo);
    }

    SetupVisibilityFromEntities(this, nWorldId, pVisInfo);
}
