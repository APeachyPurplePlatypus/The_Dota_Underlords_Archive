// src: public Source SDK game/server/player.cpp CBasePlayer::FindPickerEntityClass and entitylist.cpp
//      CGlobalEntityList::FindEntityClassNearestFacing; str "NULL entity in global entity list!\n", "worldent", "soundent";
//      RTTI .?AVCBasePlayer@@ slot 560 (+0x1180)
#include "source2/server_entities.h"
#include "source2/server_world_gamesystem.h"
#include "source2/entity_identity_match.h"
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

static inline CBaseEntity* FindEntityClassNearestFacing(const Vector& origin, const Vector& facing, float threshold, const char* classname) {
    float bestDot = threshold;
    CBaseEntity* best_ent = nullptr;

    for (const CEntityIdentity* pInfo = g_pWorldEntitySystem->m_EntityList.m_pFirstActiveEntity; pInfo; pInfo = pInfo->m_pNext) {
        CBaseEntity* ent = pInfo->m_pInstance;
        if (!ent) {
            DevWarning("NULL entity in global entity list!\n");
            continue;
        }

        if (IsPointSized(ent))
            continue;

        const Vector& vecEntOrigin = ent->m_pGameSceneNode->GetAbsOrigin();
        Vector to_ent;
        to_ent.x = vecEntOrigin.x - origin.x;
        to_ent.y = vecEntOrigin.y - origin.y;
        to_ent.z = vecEntOrigin.z - origin.z;
        VectorNormalize(to_ent);
        float dot = DotProduct(facing, to_ent);
        if (dot <= bestDot)
            continue;

        if (!IdentityClassMatches(ent->m_pEntity, classname))
            continue;

        if (!IdentityClassMatches(ent->m_pEntity, "worldent") && !IdentityClassMatches(ent->m_pEntity, "soundent")) {
            bestDot = dot;
            best_ent = ent;
        }
    }
    return best_ent;
}

// server.dll:0x7ef710 (702 B)
CBaseEntity* CBasePlayer::FindPickerEntityClass(const char* pszClassname) {
    CBaseEntity* pEntity = FindEntityClassForward(pszClassname);

    if (!pEntity) {
        Vector forward;
        Vector origin;
        EyeVectors(&forward, nullptr, nullptr);
        origin = WorldSpaceCenter();
        pEntity = FindEntityClassNearestFacing(origin, forward, 0.95f, pszClassname);
    }
    return pEntity;
}
