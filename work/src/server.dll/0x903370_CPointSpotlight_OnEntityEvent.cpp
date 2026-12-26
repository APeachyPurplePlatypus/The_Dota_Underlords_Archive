// src: RTTI .?AVCPointSpotlight@@ slot 109; Source SDK game/server/point_spotlight.cpp CPointSpotlight::OnEntityEvent.
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_point_spotlight.h"

enum EntityEvent_t { ENTITY_EVENT_PARENT_CHANGED = 2 }; // public Source SDK baseentity.h
enum { MOVETYPE_FLY = 4 };                              // public Source SDK const.h

void Server_BaseEntityOnEntityEvent(CBaseEntity* pSelf, int event, void* pEventData);      // src: server.dll:0x7d97d0
void Server_EntitySetMoveType(CBaseEntity* pSelf, uint8_t nMoveType, uint8_t nMoveCollide); // src: server.dll:0x7d8f10 (Source SDK CBaseEntity::SetMoveType)
void PointSpotlight_SpotlightThink();                                                       // src: server.dll:0x9034d0

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}
inline CBaseEntity* GetMoveParent(const CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? reinterpret_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

// server.dll:0x903370 (301 B)
void CPointSpotlight::OnEntityEvent(int event, void* pEventData) {
    if (event == ENTITY_EVENT_PARENT_CHANGED) {
        if (GetMoveParent(this)) {
            m_bEfficientSpotlight = false;
            if (HandleIdentity(g_pEntityList, m_hSpotlightTarget))
                Server_EntitySetMoveType(HandleIdentity(g_pEntityList, m_hSpotlightTarget)->m_pInstance, MOVETYPE_FLY, 0);

            SetThink(&PointSpotlight_SpotlightThink, 0.0f, nullptr, nullptr);
            SetNextThink(CurTime() + 0.1f, nullptr);
        }
    }

    Server_BaseEntityOnEntityEvent(this, event, pEventData);
}
