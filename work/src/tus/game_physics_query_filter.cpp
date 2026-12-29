// src: RTTI .?AVCTraceFilter@@, server.dll:0x754bf0, client.dll:0x711f70 (530 B each).
// CGamePhysicsQuery::FilterQueryHits: filters a physics query hit list through
// CTraceFilter::ShouldHitEntity (keeping world hits and body-less hits), compacts in-place
// via SetCountNonDestructively, and returns the hit with minimum fraction (or a default
// PhysicsQueryHit_t if empty). Needs /GL (LTCG) because the shipped prologue homes r9 into
// [r11+0x20] and spills the loop index into that same shadow slot.
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/trace_filter_simple.h"
#include "source2/game_physics_query.h"
#include "source2/tier1/utlvector.h"

PhysicsQueryHit_t CGamePhysicsQuery::FilterQueryHits(
    const Vector& vStart,
    const Vector& vEnd,
    CTraceFilter* pFilter,
    CUtlVector<PhysicsQueryHit_t>& hits) {
    (void)vStart;
    (void)vEnd;

    int nWrite = 0;
    for (int i = 0; i < hits.Count(); ++i) {
        IPhysicsBody* pBody = hits[i].m_pHitBody;
        if (pBody) {
            CBaseHandle hEnt(pBody->GetEntityHandle());
            CBaseEntity* pEnt = EntityInstanceFromHandle(g_pEntityList, hEnt);
            if (pEnt && !pEnt->IsWorld() && !pFilter->ShouldHitEntity(pEnt))
                continue;
        }
        if (nWrite != i)
            hits[nWrite] = hits[i];
        ++nWrite;
    }

    hits.SetCountNonDestructively(nWrite);

    int nBest = hits.Count() + 1;
    float flMinFrac = 2.0f;
    for (int j = 0; j < hits.Count(); ++j) {
        if (hits[j].m_flFraction < flMinFrac) {
            nBest = j;
            flMinFrac = hits[j].m_flFraction;
        }
    }

    if (nBest < hits.Count())
        return hits[nBest];

    return PhysicsQueryHit_t();
}
