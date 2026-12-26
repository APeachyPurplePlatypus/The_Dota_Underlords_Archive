// src: RTTI CDAC_Modifier_Weaver_Shukuchi (adjacent to UpdateMotion at server.dll:0x1471f0);
//      guess - GetSplineSegmentLength approximates the arc length of spline segment nSegment in 10 Catmull-Rom steps
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/dac_modifier.h"
#include "source2/mathlib/vector_inlines.h"

// src: public Source SDK mathlib/mathlib.h; server.dll:0xb8a230
void Catmull_Rom_Spline(const Vector& p1, const Vector& p2, const Vector& p3, const Vector& p4, float t, Vector& output);

class CDAC_Modifier_Weaver_Shukuchi : public CDAC_Modifier {
public:
    float GetSplineSegmentLength(int nSegment); // src: guess - server.dll:0x147090

    int32_t m_nSpeed;                         // +0x840 "speed"
    int32_t m_nDamage;                        // +0x844 "damage"
    int32_t m_nRadius;                        // +0x848 "radius"
    CUtlVector<Vector> m_vecPathPoints;       // +0x850
    CUtlVector<float> m_vecSegmentTimes;      // +0x868 guess: name
    CUtlVector<float> m_vecSegmentLengths;    // +0x880 guess: name
    float m_flFirstSegmentShare;              // +0x898
    float m_flTravelTime;                     // +0x89c
    float m_flElapsedTime;                    // +0x8a0
    bool m_bFollowTarget;                     // +0x8a4
    CHandle<CBaseEntity> m_hTarget;           // +0x8a8
    CUtlVector<CDAC_NPC*> m_vecUnitsHit;      // +0x8b0
    int32_t m_nManaPerHit;                    // +0x8c8
    float m_flDamagePerBurn;                  // +0x8cc
    float m_flManaBreakDuration;              // +0x8d0
};
static_assert(offsetof(CDAC_Modifier_Weaver_Shukuchi, m_vecPathPoints) == 0x850, "m_vecPathPoints");

float CDAC_Modifier_Weaver_Shukuchi::GetSplineSegmentLength(int nSegment)
{
    float flLength = 0.0f;
    Vector vecPrev;
    Catmull_Rom_Spline(m_vecPathPoints[nSegment], m_vecPathPoints[nSegment + 1], m_vecPathPoints[nSegment + 2], m_vecPathPoints[nSegment + 3], 0.0f, vecPrev);
    for (int i = 1; i <= 10; ++i) {
        Vector vecCur;
        Catmull_Rom_Spline(m_vecPathPoints[nSegment], m_vecPathPoints[nSegment + 1], m_vecPathPoints[nSegment + 2], m_vecPathPoints[nSegment + 3], static_cast<float>(i) * 0.1f, vecCur);
        flLength += vecPrev.DistTo(vecCur);
        vecPrev = vecCur;
    }
    return flLength;
}
