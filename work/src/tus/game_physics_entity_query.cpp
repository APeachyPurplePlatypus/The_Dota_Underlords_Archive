// src: server.dll:0x74fb30..0x74fd0f (7ch, 479 B) / client.dll:0x70d9a0..0x70db7f (7ch, 479 B)
//      guess - CGamePhysicsEntityQuery::AddPartitionEntityIfCollides: resolves a pooled partition entity handle,
//      checks its collision property attributes against the world intersection controller, and appends it to results.

#include "source2/game_physics_entity_query.h"

#ifdef CLIENT_DLL
static inline C_BaseEntity* LookupPartitionEntity(uint32_t nHandle)
{
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    int nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
        ? CBaseHandle::ENT_ENTRY_MASK
        : static_cast<int>(nHandle & CBaseHandle::ENT_ENTRY_MASK);
    CEntityIdentity* pChunk = g_pClientEntityList->m_pIdentityChunks[nEntry / 512];
    if (!pChunk) {
        return nullptr;
    }
    CEntityIdentity* pIdent = &pChunk[nEntry % 512];
    if (!pIdent || pIdent->m_EHandle != nHandle) {
        return nullptr;
    }
    return reinterpret_cast<C_BaseEntity*>(pIdent->m_pInstance);
}
#else
static inline CBaseEntity* LookupPartitionEntity(uint32_t nHandle)
{
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    int nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
        ? CBaseHandle::ENT_ENTRY_MASK
        : static_cast<int>(nHandle & CBaseHandle::ENT_ENTRY_MASK);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nEntry / 512];
    if (!pChunk) {
        return nullptr;
    }
    CEntityIdentity* pIdent = &pChunk[nEntry % 512];
    if (!pIdent || pIdent->m_EHandle != nHandle) {
        return nullptr;
    }
    return pIdent->m_pInstance;
}
#endif

void CGamePhysicsEntityQuery::AddPartitionEntityIfCollides(
    CUtlVector<PhysicsEntityQueryResult_t>* pResults,
    int nPartitionIndex,
    const RnQueryAttr_t& queryAttr)
{
    uint32_t hRaw = g_vecPartitionEntityHandles[nPartitionIndex].m_Index;
#ifdef CLIENT_DLL
    C_BaseModelEntity* pEntity = static_cast<C_BaseModelEntity*>(LookupPartitionEntity(hRaw));
#else
    CBaseModelEntity* pEntity = static_cast<CBaseModelEntity*>(LookupPartitionEntity(hRaw));
#endif
    if (pEntity && pEntity->m_pCollision) {
        RnCollisionAttr_t entityAttr =
            *reinterpret_cast<const RnCollisionAttr_t*>(&pEntity->m_Collision.m_collisionAttribute.m_nInteractsAs);
        entityAttr.m_nEntityId = hRaw;
        if (g_pPhysicsGameSystem->GetWorld(WorldGroupId_t(0), 0)->m_pWorld->GetCollisionGroups()->ShouldCollide(queryAttr, entityAttr)) {
            int nIdx = pResults->AddToTail();
            (*pResults)[nIdx].m_CollisionAttr = entityAttr;
        }
    }
}
