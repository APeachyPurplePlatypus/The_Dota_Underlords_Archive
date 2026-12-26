// src: public Source SDK 2013 game/server/point_spotlight.cpp CPointSpotlight::CreateEfficientSpotlight (without the OnOn output, which
//      this build does not fire here); called by CPointSpotlight::Activate (server.dll:0x9032f0)
#include "source2/server_engine_entity_ops.h"
#include "source2/server_point_spotlight.h"
#include "source2/server_spotlight_end.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_entity_handle_lookup.h"

enum { MOVETYPE_NONE = 0, MOVECOLLIDE_DEFAULT = 0 }; // public Source SDK const.h

void Server_EulSetAbsOrigin(CGameSceneNode* pNode, const Vector* pPos);                     // src: server.dll:0x759bd0 (CGameSceneNode::SetAbsOrigin)
void Server_EntitySetMoveType(CBaseEntity* pSelf, uint8_t nMoveType, uint8_t nMoveCollide); // src: server.dll:0x7d8f10 (Source SDK CBaseEntity::SetMoveType)

// src: public Source SDK baseentity_shared.h GetAbsOrigin; the scene node brings its transform up to date first
inline const Vector& GetAbsOrigin(CBaseEntity* pEntity)
{
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

inline CSpotlightEnd* GetSpotlightEnd(const CBaseHandle& hTarget)
{
    return static_cast<CSpotlightEnd*>(EntityOfHandle(hTarget));
}

// server.dll:0x902f50 (920 B)
void CPointSpotlight::CreateEfficientSpotlight()
{
    if (GetSpotlightEnd(m_hSpotlightTarget) != nullptr)
        return;

    SpotlightCreate();
    m_vSpotlightCurrentPos = SpotlightCurrentPos();
    Server_EulSetAbsOrigin(GetSpotlightEnd(m_hSpotlightTarget)->m_pGameSceneNode, &m_vSpotlightCurrentPos);
    GetSpotlightEnd(m_hSpotlightTarget)->m_vSpotlightOrg = GetAbsOrigin(this);
    VectorSubtract(GetAbsOrigin(GetSpotlightEnd(m_hSpotlightTarget)), GetSpotlightEnd(m_hSpotlightTarget)->m_vSpotlightOrg,
                   GetSpotlightEnd(m_hSpotlightTarget)->m_vSpotlightDir);
    m_flSpotlightCurLength = VectorNormalize(GetSpotlightEnd(m_hSpotlightTarget)->m_vSpotlightDir);
    Server_EntitySetMoveType(GetSpotlightEnd(m_hSpotlightTarget), MOVETYPE_NONE, MOVECOLLIDE_DEFAULT);
    ComputeRenderInfo();
}
