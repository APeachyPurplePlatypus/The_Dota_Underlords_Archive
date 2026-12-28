// src: public Source SDK game/server/logicentities.cpp CLogicDistanceAutosave (SaveThink and InputSave test the distance).
#define GAME_DLL
#include "source2/server_logic_distance_autosave.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_entity_think.h"
#include "source2/server_game_clients.h"

__declspec(dllimport) void DevMsg(const char* pMsg, ...); // src: imp:tier0.dll!DevMsg

// src: public Source SDK game/server/util.cpp UTIL_PlayerByIndex and ToBasePlayer, with the lookup of the matched server.dll:0x81b100
inline CBasePlayer* PlayerByIndex(int nIndex) {
    if (nIndex < 1 || !gpGlobals || nIndex > gpGlobals->m_nMaxClients)
        return nullptr;

    CBaseEntity* pEntity = FindWorldEntityByIndex(g_pWorldEntitySystem, nIndex);
    if (!pEntity || !pEntity->IsPlayer())
        return nullptr;
    return static_cast<CBasePlayer*>(pEntity);
}

// server.dll:0x887970 (388 B)
bool CLogicDistanceAutosave::CanSave() {
    CBaseEntity* pTarget = FindEntityByName(nullptr, m_iszTargetEntity, this);
    if (pTarget) {
        CBasePlayer* pPlayer = PlayerByIndex(1);
        if (pPlayer) {
            float flDistance = (pPlayer->m_pGameSceneNode->GetAbsOrigin() - pTarget->m_pGameSceneNode->GetAbsOrigin()).Length();
            return flDistance >= m_flDistanceToPlayer;
        }
    } else {
        DevMsg("Failed to find entity %s during an autosave at distance from!\n", m_iszTargetEntity.m_pString ? m_iszTargetEntity.m_pString : "");
        Entity_SetThink(this, nullptr, 0.0f, ThinkContextToken(), nullptr);
    }
    return false;
}
