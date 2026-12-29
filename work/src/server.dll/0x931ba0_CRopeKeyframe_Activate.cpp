// src: RTTI (.?AVCRopeKeyframe@@, .?AVCRopeKeyframeAlias_move_rope@@ in server.dll);
//      schema (work/schemas/server.dll.json: CRopeKeyframe sizeof=0x690, base CBaseModelEntity 0x638);
//      Source SDK 2013 game/server/rope.cpp (CRopeKeyframe::Activate).
// Reconstructed Source 2 server CRopeKeyframe::Activate (server.dll:0x931ba0, 579 B, 4 chunks).

#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/server_rope_keyframe.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_entity_component.h"
#include "source2/server_collision_vphysics_init.h"
#include "source2/networkvar_plain_member.h"

enum {
    SF_ROPE_RESIZE = 1,
    ROPE_RESIZE = 1,
    ROPE_LOCK_END_POINT = 2,
    ROPE_COLLIDE = 8,
};

NETWORK_VAR_CHANGER(CRopeKeyframe, m_RopeFlags)
NETWORK_VAR_CHANGER(CRopeKeyframe, m_hStartPoint)
NETWORK_VAR_CHANGER(CRopeKeyframe, m_hEndPoint)
NETWORK_VAR_CHANGER(CRopeKeyframe, m_iStartAttachment)
NETWORK_VAR_CHANGER(CRopeKeyframe, m_iEndAttachment)

template <class Changer, class Type>
inline Type& GetNetworkVarForModify(Type& var) {
    Changer::NetworkStateChanged(&var);
    return var;
}

// server.dll:0x931ba0 (579 B, 4 chunks: 0x931ba0, 0x931bd9, 0x931d5f, 0x931d99)
void CRopeKeyframe::Activate(int nActivateType) {
    CBaseEntity::Activate(nActivateType);
    CollisionProp_UpdateServerPartitionMask(&m_Collision);

    if (!m_bCreatedFromMapFile) {
        return;
    }

    CBaseEntity* pEnd = FindEntityByName(nullptr, m_iNextLinkName, this);
    if (pEnd) {
        SetAttachmentPoint(
            GetNetworkVarForModify<CRopeKeyframe_NetworkVar_m_hEndPoint>(m_hEndPoint),
            GetNetworkVarForModify<CRopeKeyframe_NetworkVar_m_iEndAttachment>(m_iEndAttachment),
            pEnd);
        if (m_spawnflags & SF_ROPE_RESIZE) {
            SetNetworkVar<CRopeKeyframe_NetworkVar_m_RopeFlags>(
                m_RopeFlags, static_cast<uint16_t>(m_RopeFlags | ROPE_RESIZE));
        }
    } else if (m_fLockedPoints & ROPE_LOCK_END_POINT) {
        SetNetworkVar<CRopeKeyframe_NetworkVar_m_RopeFlags>(
            m_RopeFlags, static_cast<uint16_t>(m_RopeFlags & ~ROPE_COLLIDE));
    }

    SetAttachmentPoint(
        GetNetworkVarForModify<CRopeKeyframe_NetworkVar_m_hStartPoint>(m_hStartPoint),
        GetNetworkVarForModify<CRopeKeyframe_NetworkVar_m_iStartAttachment>(m_iStartAttachment),
        this);

    CGameSceneNode* pSceneNode = GetBodyComponent(m_pEntity)->m_pSceneNode;
    if (pSceneNode->m_bForceParentToBeNetworked[0] != 1) {
        pSceneNode->m_bForceParentToBeNetworked[0] = 1;
        if (CGameSceneNode* pParentNode = pSceneNode->m_pParent) {
            if (CBaseEntity* pParentOwner = static_cast<CBaseEntity*>(pParentNode->m_pOwner)) {
                uint8_t& nOwnedCounter = reinterpret_cast<uint8_t&>(
                    pParentOwner->m_NetworkTransmitComponent.m_bTransmitStateCached);
                ++nOwnedCounter;
                pParentOwner->m_NetworkTransmitComponent.m_nTransmitFlags =
                    (pParentOwner->m_NetworkTransmitComponent.m_nTransmitFlags & ~0x18u) | 4u;
            }
        }
    }

    UpdatePositionWatchers();
    EndpointsChanged();
}
