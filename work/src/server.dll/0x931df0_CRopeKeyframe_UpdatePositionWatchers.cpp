// src: RTTI (.?AVCRopeKeyframe@@, .?AVIPositionWatcher@@ in server.dll);
//      schema (work/schemas/server.dll.json: CRopeKeyframe sizeof=0x690, base CBaseModelEntity 0x638,
//              m_hStartPoint +0x680, m_hEndPoint +0x684);
//      Source SDK 2013 game/server/rope.cpp (CRopeKeyframe + WatchPositionChanges).
// Reconstructed Source 2 server CRopeKeyframe::UpdatePositionWatchers (server.dll:0x931df0, 311 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "include/w174_dac_entity_lookup.h"

void WatchPositionChanges(CBaseEntity* pWatcher, CBaseEntity* pMovingEntity, int nWatchFlags); // src: guess - server.dll:0x8b74a0

class IPositionWatcher {
public:
    virtual void NotifyPositionChanged(CBaseEntity* pEntity) = 0;
};

class CRopeKeyframe : public CBaseModelEntity, public IPositionWatcher {
public:
    void UpdatePositionWatchers(); // src: guess - server.dll:0x931df0 (311 B)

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
    uint16_t m_RopeLength;                // +0x672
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
static_assert(offsetof(CRopeKeyframe, m_RopeFlags) == 0x640, "CRopeKeyframe::m_RopeFlags");
static_assert(offsetof(CRopeKeyframe, m_hStartPoint) == 0x680, "CRopeKeyframe::m_hStartPoint");
static_assert(offsetof(CRopeKeyframe, m_hEndPoint) == 0x684, "CRopeKeyframe::m_hEndPoint");
static_assert(sizeof(CRopeKeyframe) == 0x690, "CRopeKeyframe size");

// server.dll:0x931df0 (311 B)
void CRopeKeyframe::UpdatePositionWatchers() {
    CBaseEntity* pStartPoint = GameEntityFromHandle(m_hStartPoint);
    if (pStartPoint != nullptr && (pStartPoint != this || SceneNodeOwner(m_pGameSceneNode->m_pParent) != nullptr)) {
        WatchPositionChanges(this, pStartPoint, 3);
    }
    CBaseEntity* pEndPoint = GameEntityFromHandle(m_hEndPoint);
    if (pEndPoint != nullptr && (pEndPoint != this || SceneNodeOwner(m_pGameSceneNode->m_pParent) != nullptr)) {
        WatchPositionChanges(this, pEndPoint, 3);
    }
}
