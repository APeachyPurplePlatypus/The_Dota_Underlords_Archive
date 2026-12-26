// src: public Source SDK game/shared/gamemovement.cpp CGameMovement::LockTraceFilter;
//      RTTI .?AVCGameMovement@@ (vtable slot 82), .?AVCTraceFilterSkipTwoEntities@@ (dyninit client.dll:0x4e050, vtable 0xe507c8);
//      client.dll:0x8576d0 (168 B).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/client_gamemovement.h"
#include "source2/trace_filter_simple.h"

class CTraceFilterSkipTwoEntities : public CTraceFilterSimple {
public:
    CBaseEntity* m_pPassEnt2; // +0x40
};
static_assert(sizeof(CTraceFilterSkipTwoEntities) == 0x48, "CTraceFilterSkipTwoEntities size");

static int s_nTraceFilterCount;                   // src: client.dll:0x118eab8 (guess: name)
static CTraceFilterSkipTwoEntities s_TraceFilter[8]; // src: client.dll:0x1172560 (dyninit 0x4e050)

static inline CEntityIdentity* EntityListIdentity(const CConcreteEntityListView* pList, CBaseHandle h)
{
    if (h.m_Index == 0xFFFFFFFFu || h.m_Index == 0xFFFFFFFEu)
        return nullptr;
    int i = h.m_Index & 0x7FFFu;
    CEntityIdentity* pChunk = pList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pId = &pChunk[static_cast<uint32_t>(i) % 512];
    if (!pId || pId->m_EHandle != h.m_Index)
        return nullptr;
    return pId;
}

// client.dll:0x8576d0 (168 B)
ITraceFilter* CGameMovement::LockTraceFilter(int collisionGroup)
{
    if (s_nTraceFilterCount >= 8)
        return nullptr;

    CTraceFilterSkipTwoEntities* pFilter = &s_TraceFilter[s_nTraceFilterCount++];
    CEntityIdentity* pId = EntityListIdentity(g_pEntityList, mv->m_nPlayerHandle);
    pFilter->SetPassEntity(pId ? pId->m_pInstance : nullptr);
    pFilter->m_nFlags |= 2;
    pFilter->m_nCollisionGroup = static_cast<uint8_t>(collisionGroup);
    return reinterpret_cast<ITraceFilter*>(pFilter);
}
