// src: RTTI (.?AVCRopeKeyframe@@, .?AVIPositionWatcher@@ in server.dll);
//      schema (work/schemas/server.dll.json: CRopeKeyframe sizeof=0x690, base CBaseModelEntity 0x638,
//              m_RopeLength +0x672, m_hStartPoint +0x680, m_hEndPoint +0x684);
//      Source SDK 2013 game/server/rope.cpp CRopeKeyframe::RecalculateLength.
// Reconstructed Source 2 server CRopeKeyframe::RecalculateLength (server.dll:0x931f30, 439 B).

#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"
#include "../../../include/source2/mathlib/vector_inlines.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0

inline int RopeEntityEntryIndex(const CBaseHandle& h) {
    if (!h.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

// noinline: forceinline, matches shipped inline handle lookup (work/notes/entity-handle-lookup-canonical-w174.md)
__forceinline CEntityIdentity* RopeLookupIdentity(const CConcreteEntityListView* pList, const CBaseHandle& hEnt) {
    if (hEnt.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int i = RopeEntityEntryIndex(hEnt);
    CEntityIdentity* pChunk = pList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index)
        return nullptr;
    return pIdentity;
}

// noinline: forceinline, split identity-then-instance lookup (w193)
__forceinline CBaseEntity* RopeGameEntityInstance(CBaseHandle hEnt) {
    CEntityIdentity* pIdentity = RopeLookupIdentity(
        reinterpret_cast<const CConcreteEntityListView*>(&g_pGameEntitySystem->m_EntityList), hEnt);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

// noinline: forceinline, Form-B handle lookup
__forceinline CBaseEntity* RopeGameEntityFromHandle(const CBaseHandle& h) {
    return RopeGameEntityInstance(
        CBaseHandle(RopeEntityEntryIndex(h) | ((int)h.GetSerialNumber() << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS)));
}

class IPositionWatcher {
public:
    virtual void NotifyPositionChanged(CBaseEntity* pEntity) = 0;
};

inline const Vector& EntityAbsOrigin(const CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

class CRopeKeyframe : public CBaseModelEntity, public IPositionWatcher {
public:
    typedef CRopeKeyframe ThisClass;

    void RecalculateLength(); // src: Source SDK 2013 - server.dll:0x931f30 (439 B)

    uint64_t m_RopeFlags;                 // +0x640
    int64_t m_iNextLinkName;              // +0x648
    int32_t m_Slack;                      // +0x650
    float m_Width;                        // +0x654
    float m_TextureScale;                 // +0x658
    int8_t m_nSegments;                   // +0x65c
    bool m_bConstrainBetweenEndpoints;    // +0x65d
    uint64_t m_strRopeMaterialModel;      // +0x660
    int64_t m_iRopeMaterialModelIndex;    // +0x668
    uint8_t m_Subdiv;                     // +0x670
    int8_t m_nChangeCount;                // +0x671
    CNetworkVar(uint16_t, m_RopeLength);  // +0x672
    uint8_t m_fLockedPoints;              // +0x674
    bool m_bCreatedFromMapFile;           // +0x675
    float m_flScrollSpeed;                // +0x678
    bool m_bStartPointValid;              // +0x67c
    bool m_bEndPointValid;                // +0x67d
    CBaseHandle m_hStartPoint;            // +0x680
    CBaseHandle m_hEndPoint;              // +0x684
    int16_t m_iStartAttachment;           // +0x688
    int16_t m_iEndAttachment;             // +0x68a
};
static_assert(offsetof(CRopeKeyframe, m_RopeLength) == 0x672, "CRopeKeyframe::m_RopeLength");
static_assert(offsetof(CRopeKeyframe, m_hStartPoint) == 0x680, "CRopeKeyframe::m_hStartPoint");
static_assert(offsetof(CRopeKeyframe, m_hEndPoint) == 0x684, "CRopeKeyframe::m_hEndPoint");
static_assert(sizeof(CRopeKeyframe) == 0x690, "CRopeKeyframe size");

// server.dll:0x931f30 (439 B)
void CRopeKeyframe::RecalculateLength() {
    CBaseEntity* pEndPoint = RopeGameEntityFromHandle(m_hEndPoint);
    if (pEndPoint != nullptr) {
        CBaseEntity* pStartPoint = RopeGameEntityFromHandle(m_hStartPoint);
        m_RopeLength = static_cast<uint16_t>(static_cast<int>((EntityAbsOrigin(pStartPoint) - EntityAbsOrigin(pEndPoint)).Length()));
    } else {
        m_RopeLength = 0;
    }
}
