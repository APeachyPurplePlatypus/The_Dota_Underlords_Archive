// src: guess - populates CGameTrace from a physics shape-cast result (server.dll:0x74f5f0, client.dll:0x70d460)
#include "source2/server_entities.h"
#include "source2/game_physics_query.h"

extern Vector vec3_origin; // src: server.dll:0x12557a0

// src: public Source 2 SDK entity2/concreteentitylist.h LookupEntity (identity form)
static inline CEntityIdentity* LookupPhysicsEntityIdentity(uint32_t hEntity)
{
    if (hEntity == 0xFFFFFFFFu || hEntity == 0xFFFFFFFEu)
        return nullptr;
    int idx = static_cast<int>(hEntity & CBaseHandle::ENT_ENTRY_MASK);
    int chunk = idx >> 9;
    if (static_cast<uint32_t>(chunk) >= 64u)
        return nullptr;
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[chunk];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pId = &pChunk[idx & 0x1FF];
    if (pId && pId->m_EHandle == hEntity)
        return pId;
    return nullptr;
}

static inline CEntityInstance* LookupPhysicsEntity(uint32_t hEntity)
{
    CEntityIdentity* pId = LookupPhysicsEntityIdentity(hEntity);
    return pId ? reinterpret_cast<CEntityInstance*>(pId->m_pInstance) : nullptr;
}

// src: guess - converts PhysicsShapeCastResult_t to CGameTrace (called at server.dll:0x753406)
void PopulateGameTraceFromCastResult(CGameTrace* pTrace, const Vector& vStart, const Vector& vEnd, const PhysicsShapeCastResult_t& hit)
{
    if (hit.m_flFraction >= 1.0f) {
        pTrace->m_vStartPos = vStart;
        pTrace->m_vEndPos = vEnd;
        pTrace->m_flFraction = 1.0f;
        pTrace->m_bStartInSolid = false;
        pTrace->m_vHitNormal = vec3_origin;
        pTrace->m_nTriangle = -1;
    } else {
        IPhysicsBody* pBody = hit.m_pHitBody;
        IPhysicsShape* pShape = hit.m_pHitShape;
        uint32_t hEntity = pBody->GetEntityHandle();
        const RnCollisionAttr_t* pAttr = pShape->GetCollisionAttr();

        pTrace->m_hBody = pBody;
        pTrace->m_hShape = pShape;
        pTrace->m_ShapeAttributes = *pAttr;
        pTrace->m_nContents = pAttr->m_nInteractsAs;
        pTrace->m_pSurfaceProperties = pShape->GetMaterial()->m_pSurfaceProperties;
        pTrace->m_vStartPos = vStart;
        pTrace->m_vEndPos = vStart * (1.0f - hit.m_flFraction) + vEnd * hit.m_flFraction;
        pTrace->m_flFraction = hit.m_flFraction;
        pTrace->m_bStartInSolid = (hit.m_flFraction == 0.0f);

        Vector vHitNormal = hit.m_vHitNormal;
        pTrace->m_ShapeAttributes.m_nEntityId = hEntity;
        pTrace->m_pEnt = LookupPhysicsEntity(hEntity);
        pTrace->m_vHitNormal = vHitNormal;
        pTrace->m_flHitOffset = DotProduct(vHitNormal, hit.m_vHitPoint);
        pTrace->m_nTriangle = hit.m_nTriangle;
    }
}
