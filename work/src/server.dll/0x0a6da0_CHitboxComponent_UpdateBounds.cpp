// src: RTTI (.?AVCHitboxComponent@@); schema (CCollisionProperty, CHitboxComponent in client_entities.h);
//      disasm server.dll:0x0a6da0 (called by CDirtySpatialPartitionEntityList / collisionproperty.cpp at 0x802a9a).
// Canonical recipe (game area): --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include
#define SOURCE2_NO_GLOBAL_NEW
#include <xmmintrin.h>
#include "source2/server_entities.h"

extern void HitboxComponent_AllocTableEntry(CHitboxComponent* pSelf, CBaseEntity* pEntity); // guess: server.dll 0x0a6ab0
extern __m128* g_pHitboxBounds; // guess: server.dll 0x126f218 (pairs of min/max fltx4 bounds per hitbox component slot)

static inline int EntitySystemEntryIndex(const CBaseHandle& h) {
    if (!h.IsValid()) {
        return CBaseHandle::ENT_ENTRY_MASK;
    }
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

// Split identity/instance lookup (work/notes/entity-handle-lookup-canonical-w174.md, w193/w196).
// noinline: forceinline, expanded at call site in shipped server.dll:0x0a6da0
static __forceinline CEntityIdentity* EntityListIdentity(const CConcreteEntityListView* pList, const CBaseHandle& hEnt) {
    if (hEnt.m_Index > 0xFFFFFFFDu) {
        return nullptr;
    }
    int i = EntitySystemEntryIndex(hEnt);
    CEntityIdentity* pChunk = pList->m_pChunks[i / 512];
    if (!pChunk) {
        return nullptr;
    }
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index) {
        return nullptr;
    }
    return pIdentity;
}

// noinline: forceinline, expanded at call site in shipped server.dll:0x0a6da0
static __forceinline CBaseEntity* EntityFromHandle(const CBaseHandle& h) {
    CEntityIdentity* p = EntityListIdentity(g_pEntityList, h);
    return p ? p->m_pInstance : nullptr;
}

static inline __m128 LoadUnaligned3SIMD(const Vector& v) {
    __m128 x = _mm_load_ss(&v.x);
    __m128 y = _mm_load_ss(&v.y);
    __m128 z = _mm_load_ss(&v.z);
    __m128 xy = _mm_movelh_ps(x, y);
    return _mm_shuffle_ps(xy, z, _MM_SHUFFLE(2, 0, 2, 0));
}

static inline __m128 SetWToZeroSIMD(__m128 a) {
    __m128 zero = _mm_setzero_ps();
    __m128 tmp = _mm_move_ss(a, zero);
    tmp = _mm_shuffle_ps(tmp, tmp, _MM_SHUFFLE(0, 2, 1, 0));
    return _mm_move_ss(tmp, a);
}

// src: guess - CHitboxComponent::UpdateBounds(CCollisionProperty*) (server.dll 0x0a6da0, 284 B)
void HitboxComponent_UpdateBounds(CHitboxComponent* pSelf, CCollisionProperty* pCollision) {
    if (pSelf->m_nTableIndex == -1) {
        CBaseEntity* pOuter = static_cast<CBaseEntity*>(pCollision->m_pOuter);
        HitboxComponent_AllocTableEntry(pSelf, EntityFromHandle(pOuter->GetEntityHandle()));
    }
    if (pSelf->m_nTableIndex != -1) {
        Vector vecMins;
        Vector vecMaxs;
        pCollision->WorldSpaceSurroundingBounds(&vecMins, &vecMaxs);
        int nBase = pSelf->m_nTableIndex * 2;
        g_pHitboxBounds[nBase] = SetWToZeroSIMD(LoadUnaligned3SIMD(vecMins));
        g_pHitboxBounds[nBase + 1] = SetWToZeroSIMD(LoadUnaligned3SIMD(vecMaxs));
    }
}
