// src: str "Debug bits toggled on '%s' (class='%s', index='%d')"; called by the "ent_*" debug commands (server.dll:0x3ef4f0..0x3f02c0)
#include "source2/entity_class_init.h"
#include "source2/entity_debug_game_system.h"
#include "source2/server_entities.h"

__declspec(dllimport) void DevMsg(const char* pszFormat, ...); // imp:tier0.dll!?DevMsg@@YAXPEBDZZ (server.dll:0xc4c598)

CBaseEntity* GetNextCommandEntity(CBasePlayer* pPlayer, const char* name, CBaseEntity* ent); // src: server.dll:0x790ad0 (public SDK name)

enum : uint64_t { OVERLAY_NOT_SET_BY_TOGGLE = 0x9640 }; // guess: name; bits that a first toggle leaves out (server.dll:0x3ebffc)

static inline const char* EntityNameOrEmpty(const CEntityInstance* pEntity) { // guess: name
    return pEntity->m_pEntity->m_name ? pEntity->m_pEntity->m_name : "";
}

// server.dll:0x3ee510 (400 B). guess: name, from public Source SDK game/server/baseentity.cpp SetDebugBits; here with a radius around the
// player. Matches as an object file of its own. In the /GL link of tus/server_notify_debug_overlay.cpp it does not, because that link
// expands ToggleBits (0x3ebf40) here, which the shipped code calls.
// Every entity the name stands for reports the bits as switched on and then toggles them.
void SetDebugBits(CBaseEntity* pPlayer, const char* pszTarget, uint64_t nOverlayBits, float flRadius) {
    CEntityDebugGameSystem* pDebugSystem = g_pEntityDebugGameSystem;
    if (!pDebugSystem)
        return;
    float flRadiusSqr = flRadius * flRadius;
    CBasePlayer* pCommandPlayer = static_cast<CBasePlayer*>(pPlayer);
    for (CBaseEntity* pEntity = GetNextCommandEntity(pCommandPlayer, pszTarget, nullptr); pEntity != nullptr;
         pEntity = GetNextCommandEntity(pCommandPlayer, pszTarget, pEntity)) {
        if (flRadius > 0.0f &&
            pPlayer->m_pGameSceneNode->GetAbsOrigin().DistToSqr(pEntity->m_pGameSceneNode->GetAbsOrigin()) >= flRadiusSqr)
            continue;
        const CEntityClass* pClass = static_cast<const CEntityClass*>(pEntity->m_pEntity->m_pClass);
        const char* pszName = EntityNameOrEmpty(pEntity);
        DevMsg("Debug bits toggled on '%s' (class='%s', index='%d')\n", pszName, pClass->m_pClassInfo->m_pszClassName, pEntity->GetEntityIndex().Get());
        pDebugSystem->ToggleDebugOverlayBits(pEntity, nOverlayBits & ~OVERLAY_NOT_SET_BY_TOGGLE);
    }
}
