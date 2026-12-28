// src: public Source SDK game/server/triggers.cpp CTriggerProximity::MeasureThink (named in the data description 0x980330).
#define GAME_DLL
#include "source2/server_trigger_proximity.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/mathlib/vector_inlines.h"

#define TICK_NEVER_THINK (-1) // public Source SDK

// src: public Source SDK CBaseEntity::GetLocalOrigin; the origin lives in the scene node
inline const Vector& GetLocalOrigin(const CBaseEntity* pEntity) { return pEntity->m_pGameSceneNode->m_vecOrigin.m_vecValue; }

// server.dll:0x980b90 (793 B)
void CTriggerProximity::MeasureThink() {
    if (EntityInstanceFromHandle(g_pEntityList, m_hMeasureTarget) == nullptr) {
        SetThink(nullptr, 0.0f, CUtlStringToken(), nullptr);
        SetNextThink(TICK_NEVER_THINK, CUtlStringToken());
        return;
    }

    // Traverse our list of touchers and find the entity that is closest to the measure target.
    float fMinDistance = m_fRadius + 100;
    CBaseEntity* pNearestEntity = nullptr;

    const CUtlVector<CHandle<CBaseEntity>>* pTouching = &m_hTouchingEntities;
    if (pTouching) {
        for (int i = 0; i < pTouching->Count(); ++i) {
            CBaseEntity* pEntity = EntityInstanceFromHandle(g_pEntityList, pTouching->Element(i));

            // If this is an entity that we care about, check its distance.
            if (pEntity != nullptr && PassesTriggerFilters(pEntity)) {
                CBaseEntity* pTarget = EntityInstanceFromHandle(g_pEntityList, m_hMeasureTarget);
                float flDistance = (GetLocalOrigin(pEntity) - GetLocalOrigin(pTarget)).Length();
                if (flDistance < fMinDistance) {
                    fMinDistance = flDistance;
                    pNearestEntity = pEntity;
                }
            }
        }

        // Update our output with the nearest entity distance, normalized to [0..1].
        if (fMinDistance <= m_fRadius) {
            fMinDistance /= m_fRadius;
            if (fMinDistance != m_NearestEntityDistance.Get())
                m_NearestEntityDistance.Set(fMinDistance, pNearestEntity, this);
        }
    }

    SetNextThink(CurTime(), CUtlStringToken());
}
