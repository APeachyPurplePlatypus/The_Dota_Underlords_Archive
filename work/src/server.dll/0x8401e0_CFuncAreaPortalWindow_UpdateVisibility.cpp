// src: RTTI .?AVCFuncAreaPortalWindow@@ slot 215; public Source SDK game/server/func_areaportalwindow.cpp, collisionproperty.cpp CalcDistanceFromPoint.
#define GAME_DLL
#include "source2/server_func_areaportal_window.h"
#include "source2/mathlib/vector_inlines.h"
#include <float.h>

#define FADE_DIST_BUFFER 10 // public Source SDK func_areaportalwindow.cpp
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

void CalcClosestPointOnAABB(const Vector& mins, const Vector& maxs, const Vector& point, Vector& closestOut); // server.dll:0xb89740 (public Source SDK)

inline CGameSceneNode* CCollisionProperty::GetSceneNode() const { return static_cast<CBaseEntity*>(m_pOuter)->m_pGameSceneNode; }

inline float CCollisionProperty::CalcDistanceFromPoint(const Vector& vecWorldPt) const {
    Vector localPt, localClosestPt;
    WorldToCollisionSpace(vecWorldPt, &localPt);
    CalcClosestPointOnAABB(m_vecMins, m_vecMaxs, localPt, localClosestPt);
    return localPt.DistTo(localClosestPt) * GetSceneNode()->GetAbsScale();
}

inline bool CFuncAreaPortalWindow::IsWindowOpen(const CUtlVector<Vector>& vOrigins, float fovDistanceAdjustFactor) {
    // NOTE: this will do weird things if you're using very large FOVs
    float flDist = FLT_MAX;
    for (int i = 0; i < vOrigins.Count(); ++i) {
        float flTestDist = m_Collision.CalcDistanceFromPoint(vOrigins[i]);
        flDist = MIN(flTestDist, flDist);
    }

    if (flDist == FLT_MAX)
        return false;

    return (flDist * fovDistanceAdjustFactor) <= (m_flFadeDist + FADE_DIST_BUFFER);
}

// server.dll:0x8401e0 (354 B)
bool CFuncAreaPortalWindow::UpdateVisibility(const CUtlVector<Vector>& vOrigins, float fovDistanceAdjustFactor, bool& bIsOpenOnClient) {
    if (!IsWindowOpen(vOrigins, fovDistanceAdjustFactor))
        bIsOpenOnClient = false;
    return false;
}
