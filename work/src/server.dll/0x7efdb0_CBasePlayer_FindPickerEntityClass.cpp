// src: RTTI .?AVCBasePlayer@@ slot 563; public Source SDK game/server/player.cpp CBasePlayer::FindPickerEntityClass
//      and entitylist.cpp CGlobalEntityList::FindEntityClassNearestFacing; str "NULL entity in global entity list!\n".
#include "source2/server_entities.h"
#include "source2/server_world_gamesystem.h"
#include "source2/mathlib/vector_inlines.h"

inline void CBasePlayer::CacheVehicleView() {
    if (m_nVehicleViewSavedFrame == gpGlobals->m_nFrameCount)
        return;

    IPlayerVehicle* pVehicle = static_cast<const CBasePlayer*>(this)->GetVehicle();
    if (pVehicle) {
        int nRole = pVehicle->GetPassengerRole(this);
        pVehicle->GetVehicleViewPosition(nRole, &m_vecVehicleViewOrigin, &m_vecVehicleViewAngles, &m_flVehicleViewFOV);
        m_nVehicleViewSavedFrame = gpGlobals->m_nFrameCount;
    }
}

inline void CBasePlayer::EyeVectors(Vector* pForward, Vector* pRight, Vector* pUp) {
    if (static_cast<const CBasePlayer*>(this)->GetVehicle()) {
        CacheVehicleView();
        AngleVectors(m_vecVehicleViewAngles, pForward, pRight, pUp);
    } else {
        AngleVectors(EyeAngles(), pForward, pRight, pUp);
    }
}

static inline bool IsPointSized(CBaseEntity* pEntity) {
    return !pEntity->GetCollisionProp() || pEntity->GetCollisionProp()->m_flRadius == 0.0f;
}

// server.dll:0x7efdb0 (592 B, slot 563)
CBaseEntity* CBasePlayer::FindPickerEntityClassByBinding(const CSchemaClassBinding* pClassBinding) {
    CBaseEntity* pEntity = FindEntityClassForwardByBinding(pClassBinding);
    if (!pEntity) {
        Vector forward;
        EyeVectors(&forward);
        Vector origin = WorldSpaceCenter();

        float bestDot = 0.95f;
        CBaseEntity* best_ent = nullptr;

        for (const CEntityIdentity* pInfo = g_pWorldEntitySystem->m_EntityList.m_pFirstActiveEntity; pInfo; pInfo = pInfo->m_pNext) {
            CBaseEntity* ent = pInfo->m_pInstance;
            if (!ent) {
                DevWarning("NULL entity in global entity list!\n");
                continue;
            }

            if (!SchemaClassBinding_InheritsFrom(ent->Schema_DynamicBinding(), pClassBinding))
                continue;

            if (IsPointSized(ent))
                continue;

            Vector to_ent = ent->m_pGameSceneNode->GetAbsOrigin() - origin;
            VectorNormalize(to_ent);
            float dot = DotProduct(forward, to_ent);
            if (dot > bestDot) {
                bestDot = dot;
                best_ent = ent;
            }
        }
        pEntity = best_ent;
    }
    return pEntity;
}
