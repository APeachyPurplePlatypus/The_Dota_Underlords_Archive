// src: RTTI (.?AVCRopeKeyframe@@, .?AVCRopeKeyframeAlias_move_rope@@, .?AVIPositionWatcher@@ in server.dll);
//      schema (work/schemas/server.dll.json: CRopeKeyframe sizeof=0x690, base CBaseModelEntity 0x638,
//              m_RopeFlags +0x640, m_Slack +0x650, m_nChangeCount +0x671, m_RopeLength +0x672,
//              m_bStartPointValid +0x67c, m_bEndPointValid +0x67d, m_hStartPoint +0x680, m_hEndPoint +0x684);
//      Source SDK 2013 game/server/rope.cpp (CRopeKeyframe + IPositionWatcher::NotifyPositionChanged).
// Reconstructed Source 2 server CRopeKeyframe::NotifyPositionChanged (server.dll:0x932a40, 522 B, 6 chunks).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/server_rope_keyframe.h"
#include "source2/server_engine_entity_ops.h"
#include "source2/networkvar_plain_member.h"
#include "source2/mathlib/vector_inlines.h"

enum {
    ROPE_RESIZE = 1,
};

NETWORK_VAR_CHANGER(CRopeKeyframe, m_nChangeCount)
NETWORK_VAR_CHANGER(CRopeKeyframe, m_RopeLength)

inline int RopeEntryIndex(const CBaseHandle& h) {
    if (!h.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

inline CEntityIdentity* RopeLookupIdentity(const CConcreteEntityListView* pList, const CBaseHandle& hEnt) {
    if (hEnt.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int i = RopeEntryIndex(hEnt);
    CEntityIdentity* pChunk = pList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index)
        return nullptr;
    return pIdentity;
}

inline CBaseEntity* RopeGameEntityInstance(CBaseHandle hEnt) {
    CEntityIdentity* pIdentity = RopeLookupIdentity(
        reinterpret_cast<const CConcreteEntityListView*>(&g_pGameEntitySystem->m_EntityList), hEnt);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

inline CBaseEntity* RopeEntityFromHandle(const CBaseHandle& h) {
    return RopeGameEntityInstance(
        CBaseHandle(RopeEntryIndex(h) | ((int)h.GetSerialNumber() << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS)));
}

inline const Vector& EntityAbsOrigin(const CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

// server.dll:0x932a40 (522 B, 6 chunks)
void CRopeKeyframe::NotifyPositionChanged(CBaseEntity* pEntity) {
    (void)pEntity;
    SetNetworkVar<CRopeKeyframe_NetworkVar_m_nChangeCount>(
        m_nChangeCount, static_cast<int8_t>(m_nChangeCount + 1));

    UpdateBBox();

    CBaseEntity* pStartPoint = RopeEntityFromHandle(m_hStartPoint);
    CBaseEntity* pEndPoint = RopeEntityFromHandle(m_hEndPoint);

    if ((m_RopeFlags & ROPE_RESIZE) && pStartPoint && pEndPoint) {
        int nNewLength = m_Slack + static_cast<int>((EntityAbsOrigin(pStartPoint) - EntityAbsOrigin(pEndPoint)).Length());
        if (nNewLength != m_RopeLength) {
            SetNetworkVar<CRopeKeyframe_NetworkVar_m_RopeLength>(
                m_RopeLength, static_cast<int16_t>(nNewLength));
        }
    }

    bool bStartValid = (pStartPoint != nullptr);
    if (m_bStartPointValid != bStartValid) {
        m_bStartPointValid = bStartValid;
    }

    bool bEndValid = (pEndPoint != nullptr);
    if (m_bEndPointValid != bEndValid) {
        m_bEndPointValid = bEndValid;
    }
}
