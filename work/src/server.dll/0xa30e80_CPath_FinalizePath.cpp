// src: RTTI (.?AVCPath@@); disasm server.dll:0xa30e80..0xa3165f (2015 B, 11 chunks);
//      public Source SDK NextBotPath.cpp (CPath::AssemblePrecomputedPath: segment forward/length/distance,
//      zero-length compaction, 2D curvature, terminal segment setup, optional post-processor callback).
// guess: method name (CPath::FinalizePath).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <float.h>
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_nav_path.h"

// src: public Source SDK mathlib/vector2d.h (Vector2DNormalize / Normalized2D).
static inline Vector2D Normalized2D(const Vector& v) {
    Vector2D out;
    out.x = v.x;
    out.y = v.y;
    float flLength = FastSqrt(out.x * out.x + out.y * out.y);
    if (flLength != 0.0f) {
        float flInvLength = 1.0f / flLength;
        out.x *= flInvLength;
        out.y *= flInvLength;
    } else {
        out.x = out.y = 0.0f;
    }
    return out;
}

// server.dll:0xa30e80 (2015 B, 11 chunks)
void CPath::FinalizePath() {
    m_age.Start();

    if (m_nSegmentCount == 0) {
        return;
    }

    if (m_nSegmentCount == 1) {
        m_path[0].m_forward = vec3_origin;
        m_path[0].m_length = 0.0f;
        m_path[0].m_distanceFromStart = 0.0f;
        m_path[0].m_curvature = 0.0f;
        return;
    }

    int aKeptIndices[256];
    int nKeptCount = 0;
    float flDistSoFar = 0.0f;
    for (int i = 0; i < m_nSegmentCount; ++i) {
        PathSegment_t& cur = m_path[i];
        bool bKeep = true;
        if (i < m_nSegmentCount - 1) {
            cur.m_forward = m_path[i + 1].m_pos - cur.m_pos;
            cur.m_length = VectorNormalize(cur.m_forward);
            bKeep = (cur.m_length > FLT_EPSILON);
        }
        if (bKeep) {
            aKeptIndices[nKeptCount++] = i;
        }
        cur.m_distanceFromStart = flDistSoFar;
        flDistSoFar += cur.m_length;
    }

    for (int i = 0; i < nKeptCount; ++i) {
        if (aKeptIndices[i] != i) {
            m_path[i] = m_path[aKeptIndices[i]];
        }
    }
    m_nSegmentCount = nKeptCount;

    int i;
    for (i = 1; i < m_nSegmentCount - 1; ++i) {
        if (m_path[i].m_nRouteType != 0) {
            m_path[i].m_curvature = 0.0f;
        } else {
            Vector2D vPrev = Normalized2D(m_path[i - 1].m_forward);
            Vector2D vCur = Normalized2D(m_path[i].m_forward);

            float flDot = vPrev.x * vCur.x + vPrev.y * vCur.y;
            float flCross = vPrev.x * vCur.y - vPrev.y * vCur.x;
            float flCurvature = 0.5f * (1.0f - flDot);
            m_path[i].m_curvature = flCurvature;
            if (flCross < 0.0f) {
                m_path[i].m_curvature = -flCurvature;
            }
        }
    }

    m_path[0].m_curvature = 0.0f;
    m_path[i].m_forward = m_path[i - 1].m_forward;
    m_path[i].m_length = 0.0f;
    m_path[i].m_curvature = 0.0f;

    if (m_pPostProcessor && m_pHullData) {
        m_pPostProcessor->PostProcess(this, m_pHullData);
    }
}
