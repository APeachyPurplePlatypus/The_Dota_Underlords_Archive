// src: public Source SDK game/shared/collisionproperty.cpp CCollisionProperty::ComputeSurroundingBox, ComputeRotationExpandedBounds
#define GAME_DLL
#include "source2/collision_property_inlines.h"

void ComputeHitboxSurroundingBox(CBaseAnimating* pAnim, Vector* pVecWorldMins, Vector* pVecWorldMaxs); // src: server.dll:0x6f3ef0; public Source SDK CBaseAnimating::ComputeHitboxSurroundingBox

enum { MOVETYPE_VPHYSICS = 6 }; // public Source SDK public/const.h
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

inline void CCollisionProperty::ComputeOBBBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs) {
    bool bUseVPhysics = false;
    if (GetSolid() == SOLID_VPHYSICS && static_cast<CBaseEntity*>(m_pOuter)->m_MoveType == MOVETYPE_VPHYSICS) {
        // UNDONE: This may not be necessary any more.
        IPhysicsBody* pPhysics = VPhysicsGetObject(static_cast<CBaseEntity*>(m_pOuter));
        bUseVPhysics = pPhysics && pPhysics->IsAsleep();
    }
    ComputeCollisionSurroundingBox(bUseVPhysics, pVecWorldMins, pVecWorldMaxs);
}

inline void CCollisionProperty::ComputeHitboxSurroundingBox(Vector* pVecWorldMins, Vector* pVecWorldMaxs) {
    CBaseAnimating* pAnim = static_cast<CBaseEntity*>(m_pOuter)->GetBaseAnimating();
    if (pAnim)
        ::ComputeHitboxSurroundingBox(pAnim, pVecWorldMins, pVecWorldMaxs);
}

// Expand trigger bounds..
inline void CCollisionProperty::ComputeRotationExpandedBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs) {
    if (!IsBoundsDefinedInEntitySpace()) {
        *pVecWorldMins = m_vecMins;
        *pVecWorldMaxs = m_vecMaxs;
    } else {
        float flMaxVal;
        flMaxVal = MAX(FloatMakePositive(m_vecMins.x), FloatMakePositive(m_vecMaxs.x));
        pVecWorldMins->x = -flMaxVal;
        pVecWorldMaxs->x = flMaxVal;

        flMaxVal = MAX(FloatMakePositive(m_vecMins.y), FloatMakePositive(m_vecMaxs.y));
        pVecWorldMins->y = -flMaxVal;
        pVecWorldMaxs->y = flMaxVal;

        flMaxVal = MAX(FloatMakePositive(m_vecMins.z), FloatMakePositive(m_vecMaxs.z));
        pVecWorldMins->z = -flMaxVal;
        pVecWorldMaxs->z = flMaxVal;
    }

    float flScale = GetSceneNode()->GetAbsScale();
    if (flScale != 1.0f) {
        *pVecWorldMins *= flScale;
        *pVecWorldMaxs *= flScale;
    }
}

// server.dll:0x805f10 (1060 B)
void CCollisionProperty::ComputeSurroundingBox(Vector* pVecWorldMins, Vector* pVecWorldMaxs) {
    switch (m_nSurroundType) {
    case USE_OBB_COLLISION_BOUNDS:
        ComputeOBBBounds(pVecWorldMins, pVecWorldMaxs);
        break;

    case USE_BEST_COLLISION_BOUNDS:
        ComputeCollisionSurroundingBox(GetSolid() == SOLID_VPHYSICS, pVecWorldMins, pVecWorldMaxs);
        break;

    case USE_ROTATION_EXPANDED_SEQUENCE_BOUNDS:
        ComputeRotationExpandedSequenceBounds(pVecWorldMins, pVecWorldMaxs);
        break;

    case USE_COLLISION_BOUNDS_NEVER_VPHYSICS:
        WorldSpaceTriggerBounds(pVecWorldMins, pVecWorldMaxs);
        break;

    case USE_HITBOXES:
        ComputeHitboxSurroundingBox(pVecWorldMins, pVecWorldMaxs);
        break;

    case USE_ROTATION_EXPANDED_BOUNDS:
        ComputeRotationExpandedBounds(pVecWorldMins, pVecWorldMaxs);
        break;

    case USE_SPECIFIED_BOUNDS:
        VectorMA(GetCollisionOrigin(), GetSceneNode()->GetAbsScale(), m_vecSpecifiedSurroundingMins, *pVecWorldMins);
        VectorMA(GetCollisionOrigin(), GetSceneNode()->GetAbsScale(), m_vecSpecifiedSurroundingMaxs, *pVecWorldMaxs);
        break;

    case USE_GAME_CODE:
        static_cast<CBaseEntity*>(m_pOuter)->ComputeWorldSpaceSurroundingBox(pVecWorldMins, pVecWorldMaxs);
        break;
    }
}
