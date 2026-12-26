// Link-time (/GL) group: client.dll:0x8c1540 C_TempEntsSystem::ProjectedDecal (63 B, vtable slot 9)
// paired with its real neighbour TE_ProjectedDecal (client.dll:0x8d1900, 471 B).
// src: RTTI .?AVC_TempEntsSystem@@ (vtable client.dll:0xea5660 slot 9 -> 0x8c1540);
//      client.dll:0x8d1900 traces from origin along AngleVectors(angles) * distance using phys_traceline_radius
//      (dyninit client.dll:0x3e8a0 str "phys_traceline_radius") and dispatches C_BaseEntity slot 100 (+0x320)
//      when trace.m_flFraction != 1.0f.
//      TE_ProjectedDecal does not read filter or delay, so /GL dead-arg eliminates both from ProjectedDecal's tail call.
//      TE_ProjectedDecal itself is not recorded yet because its call to TraceRayInternal (0x70dda0) also relies on
//      /GL dead-arg elimination of TraceRayInternal's unused this pointer.
// Canonical recipe: game (/GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /DCLIENT_DLL /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src).
#include "source2/client_gamemovement.h"
#include "source2/game_physics_query.h"
#include "source2/hitbox.h"
#include "source2/tempents_system.h"

extern ConVar phys_traceline_radius; // src: client.dll:0x1163250, dyninit 0x3e8a0 str "phys_traceline_radius"
extern CSource2Client* g_pSource2Client;

static inline void InitLineRay(Ray_t& ray, const Vector& start, const Vector& end) {
    ray.m_Delta = VectorAligned(end - start);
    ray.m_flRadius = phys_traceline_radius.GetFloat();
    ray.m_IsSwept = (ray.m_Delta.LengthSqr() != 0.0f);
    ray.m_Extents = VectorAligned(_mm_setzero_ps());
    ray.m_IsRay = true;
    ray.m_StartOffset = VectorAligned(_mm_setzero_ps());
    ray.m_Start = VectorAligned(start);
}

// client.dll:0x8d1900 (471 B), real neighbour, does not match yet (TraceRayInternal dead-this)
void TE_ProjectedDecal(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float distance, int index) {
    CGameTrace tr;
    Vector vecForward;
    AngleVectors(*angles, &vecForward, nullptr, nullptr);
    Vector vecEnd(
        origin->x + vecForward.x * distance,
        origin->y + vecForward.y * distance,
        origin->z + vecForward.z * distance);

    Ray_t ray;
    InitLineRay(ray, *origin, vecEnd);

    ClientTraceQuery query;
    query.m_nInteractsWith = ~0ULL;
    query.m_nInteractsExclude = 0;
    query.m_nInteractsAs = 0;
    query.m_nOwnerId = ~0u;
    query.m_nHierarchyId = 0;
    query.m_nCollisionGroup = 3;
    query.m_nFlags = (query.m_nFlags & 0xf9u) | 9u;
    query.m_nObjectSetMask = 7;

    g_pSource2Client->TraceRayInternal(ray, query, &tr);
    if (tr.m_flFraction != 1.0f) {
        int nHitbox = tr.m_pHitbox ? tr.m_pHitbox->m_nHitBoxIndex : 0;
        C_BaseEntity* pEnt = static_cast<C_BaseEntity*>(tr.m_pEnt);
        pEnt->AddDecal(*origin, vecEnd, vecEnd, nHitbox, index, false, tr, -1, nullptr);
    }
}

// client.dll:0x8c1540 (63 B), slot 9
void C_TempEntsSystem::ProjectedDecal(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float distance, int index) {
    if (!SuppressTE(filter))
        TE_ProjectedDecal(filter, delay, origin, angles, distance, index);
}
