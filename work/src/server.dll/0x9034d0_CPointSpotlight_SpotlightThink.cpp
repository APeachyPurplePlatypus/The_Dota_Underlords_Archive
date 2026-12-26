// src: public Source SDK 2013 game/server/point_spotlight.cpp CPointSpotlight::SpotlightThink
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_point_spotlight.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_think.h"

// src: public Source SDK CBaseEntity::GetMoveParent; the parent of the scene node
inline CBaseEntity* GetMoveParent(const CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

// server.dll:0x9034d0 (195 B); 1 of 6 references proven, the others masked
void CPointSpotlight::SpotlightThink() {
    if (GetMoveParent(this))
        Entity_SetNextThink(this, CurTime() + gpGlobals->m_flTickInterval, ThinkContextToken());
    else
        Entity_SetNextThink(this, CurTime() + 0.1f, ThinkContextToken());

    SpotlightUpdate();
}
