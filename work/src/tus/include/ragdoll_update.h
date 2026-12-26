#pragma once
// The simulation functions of CRagdoll, shared code of server.dll and client.dll. The including source defines CurTime() and
// RenderTime() over the global variables of its module.
// src: RTTI .?AVCRagdoll@@ slots 7 and 12; schema CRagdoll; public Source SDK game/shared/ragdoll_shared.cpp and game/client/ragdoll.cpp
#include <math.h>

#include "source2/ragdoll_shared.h"
#include "source2/mathlib/vector_inlines.h"

static inline float CurTime();
static inline float RenderTime();

// src: Source SDK public/mathlib/mathlib.h fpmin / fpmax
static inline float fpmin(float a, float b) { return (a < b) ? a : b; }
static inline float fpmax(float a, float b) { return (a > b) ? a : b; }
extern ConVar ragdoll_sleepaftertime; // src: client.dll:0x1179080, server.dll:0x128c2d0

void ClearBounds(Vector& mins, Vector& maxs); // src: server.dll:0xb8ab70 (public Source SDK mathlib.h)

// src: public Source SDK ragdoll_shared.cpp
static inline bool RagdollIsAsleep(const ragdoll_t& ragdoll)
{
    for (int i = 0; i < ragdoll.list.m_Size; ++i) {
        if (RagdollElementObject(ragdoll, i) && !RagdollElementObject(ragdoll, i)->IsAsleep())
            return false;
    }
    return true;
}

// name, signature and call structure: public SDK ragdoll_shared.cpp and ragdoll.cpp; body: from server.dll:0x92d690, differs from the
// SDK (spheres). guess: the local names of the body
static inline void RagdollComputeExactBbox(const ragdoll_t& ragdoll, const Vector& origin, Vector& outMins, Vector& outMaxs)
{
    Vector vecMins, vecMaxs;
    ClearBounds(vecMins, vecMaxs);
    for (int i = 0; i < ragdoll.list.m_Size; ++i) {
        if (!RagdollElementObject(ragdoll, i))
            continue;
        Vector vecPosition = RagdollElementObject(ragdoll, i)->GetPosition();
        float flRadius = RagdollElement(ragdoll, i).m_flRadius;
        for (int j = 0; j < 3; ++j) {
            vecMaxs[j] = fpmax(vecPosition[j] + flRadius, vecMaxs[j]);
            vecMins[j] = fpmin(vecPosition[j] - flRadius, vecMins[j]);
        }
    }
    outMins = vecMins;
    outMaxs = vecMaxs;
}

// server.dll:0x92d690, client.dll:0x88d790 (702 B)
bool CRagdoll::VPhysicsUpdate()
{
    if (m_lastUpdate == RenderTime())
        return false;

    m_origin = RagdollElementObject(m_ragdoll, 0)->GetPosition();
    m_lastUpdate = RenderTime();

    Vector vecOrigin = GetRagdollOrigin();
    RagdollComputeExactBbox(m_ragdoll, vecOrigin, m_mins, m_maxs);
    m_mins -= vecOrigin;
    m_maxs -= vecOrigin;

    bool bWasAsleep = m_allAsleep;
    m_allAsleep = RagdollIsAsleep(m_ragdoll);
    if (!m_allAsleep) {
        if (bWasAsleep)
            ResetRagdollSleepAfterTime();
        else
            CheckSettleStationaryRagdoll();
    }
    return true;
}

// client.dll:0x88da50, server.dll:0x92d950 (418 B)
void CRagdoll::CheckSettleStationaryRagdoll()
{
    // The longer it has been awake, the more movement is ignored.
    float flTolerance = fpmin(fpmax(CurTime() - m_flAwakeTime, 1.0f), 10.0f);
    Vector delta = GetRagdollOrigin() - m_vecLastOrigin;

    for (int i = 0; i < 3; ++i) {
        // It's still moving...
        if (fabs(delta[i]) > flTolerance) {
            m_flLastOriginChangeTime = CurTime();
            m_vecLastOrigin = GetRagdollOrigin();
            return;
        }
    }

    // Not stationary for long enough yet
    float dt = CurTime() - m_flLastOriginChangeTime;
    if (dt < ragdoll_sleepaftertime.GetFloat())
        return;

    for (int i = 0; i < m_ragdoll.list.m_Size; ++i) {
        if (RagdollElement(m_ragdoll, i).pObject)
            RagdollElementObject(m_ragdoll, i)->SetAwake(false);
    }

    m_allAsleep = true;
}

// server.dll:0x92db00, client.dll:0x88dc00 (162 B)
void CRagdoll::ResetRagdollSleepAfterTime()
{
    m_flLastOriginChangeTime = CurTime();
    m_flAwakeTime = CurTime();
}
