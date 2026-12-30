#pragma once
// src: RTTI (.?AVCRopeKeyframeAlias_move_rope@@, .?AVCRopeKeyframe@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CRopeKeyframe 0x690 [21 fields], CRopeKeyframeAlias_move_rope 0x690 [0 fields], base CBaseModelEntity 0x638);
//      reads server_entities.h read-only.
// Standalone Source 2 server CRopeKeyframe / CRopeKeyframeAlias_move_rope header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "entity_precache_context.h"

struct CRopeCheckTransmitInfo {
    void* m_pEdictInfo;      // +0x00
    uint32_t* m_pTransmitBits; // +0x08
};
static_assert(offsetof(CRopeCheckTransmitInfo, m_pTransmitBits) == 0x08, "CRopeCheckTransmitInfo::m_pTransmitBits");

struct CRopeEntityChunkSystem {
    uint64_t m_nHeader00;                       // +0x00
    IEntityResourceManifest* m_pDefaultManifest; // +0x08
    uint64_t m_nHeader10;                       // +0x10
    CEntityIdentity* m_pChunks[64];             // +0x18
};
static_assert(offsetof(CRopeEntityChunkSystem, m_pChunks) == 0x18, "CRopeEntityChunkSystem::m_pChunks");

class IRopeEndpointEntity {
public:
    virtual void Re00(); virtual void Re01(); virtual void Re02(); virtual void Re03(); virtual void Re04();
    virtual void Re05(); virtual void Re06(); virtual void Re07(); virtual void Re08(); virtual void Re09();
    virtual void Re10(); virtual void Re11(); virtual void Re12(); virtual void Re13(); virtual void Re14();
    virtual void Re15(); virtual void Re16(); virtual void Re17(); virtual void Re18(); virtual void Re19();
    virtual void Re20(); virtual void Re21(); virtual void Re22(); virtual void Re23(); virtual void Re24();
    virtual void Re25(); virtual void Re26(); virtual void Re27(); virtual void Re28(); virtual void Re29();
    virtual void Re30(); virtual void Re31(); virtual void Re32(); virtual void Re33(); virtual void Re34();
    virtual void Re35(); virtual void Re36(); virtual void Re37(); virtual void Re38(); virtual void Re39();
    virtual void Re40(); virtual void Re41(); virtual void Re42(); virtual void Re43(); virtual void Re44();
    virtual void Re45(); virtual void Re46(); virtual void Re47(); virtual void Re48(); virtual void Re49();
    virtual void Re50(); virtual void Re51(); virtual void Re52(); virtual void Re53(); virtual void Re54();
    virtual void Re55(); virtual void Re56(); virtual void Re57(); virtual void Re58(); virtual void Re59();
    virtual void Re60(); virtual void Re61(); virtual void Re62(); virtual void Re63(); virtual void Re64();
    virtual void Re65(); virtual void Re66(); virtual void Re67(); virtual void Re68();
    virtual void SetTransmit(CRopeCheckTransmitInfo* pInfo, bool bAlways); // slot 69 (+0x228)
};

extern CRopeEntityChunkSystem* g_pRopeEntitySystem; // src: server.dll:0x12538a0

int32_t* Server_GetEntityEntIndex(CBaseEntity* pSelf, int32_t* pOutIndex);                  // src: server.dll:0xb18d20
void Server_BaseEntitySetTransmit(CBaseEntity* pSelf, CRopeCheckTransmitInfo* pInfo, bool bAlways); // src: server.dll:0x7d9630

class IPositionWatcher {
public:
    virtual void NotifyPositionChanged(CBaseEntity* pEntity) = 0; // slot 0 (+0x00)
};

// ---- CRopeKeyframe (schema server.dll.json: sizeof 0x690, 21 fields, base CBaseModelEntity 0x638) ----
class CRopeKeyframe : public CBaseModelEntity, public IPositionWatcher {
public:
    CRopeKeyframe(); // server.dll:0x930ff0
    void Precache(CEntityPrecacheContext* pContext); // slot 5 (+0x28): server.dll:0x932c70 (782 B)
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7 (+0x38): server.dll:0x932f80 (1887 B)
    void Activate(int nActivateType) override; // slot 9 (+0x48): server.dll:0x931ba0 (579 B)
    virtual void EndpointsChanged(); // slot 215 (+0x6b8): server.dll:0x931710 (1166 B); Source SDK rope.cpp
    void NotifyPositionChanged(CBaseEntity* pEntity) override; // IPositionWatcher slot 0: server.dll:0x932a40 (522 B)
    void SetAttachmentPoint(CBaseHandle& hPoint, int16_t& iAttachment, CBaseEntity* pTarget); // server.dll:0x9315e0 (303 B)
    void UpdatePositionWatchers(); // server.dll:0x931df0 (311 B)
    void SetTransmit(CRopeCheckTransmitInfo* pInfo, bool bAlways); // server.dll:0x9320f0 (335 B)
    void UpdateBBox(); // src: guess - server.dll:0x932240 (1026 B, recomputes rope endpoint bounds)

    uint16_t m_RopeFlags;              // +0x640
    CUtlSymbolLarge m_iNextLinkName;   // +0x648
    int16_t m_Slack;                   // +0x650
    float m_Width;                     // +0x654
    float m_TextureScale;              // +0x658
    int8_t m_nSegments;                // +0x65c
    bool m_bConstrainBetweenEndpoints; // +0x65d
    uint16_t m_nConstrainPad;          // +0x65e
    CUtlSymbolLarge m_strRopeMaterialModel; // +0x660
    int64_t m_iRopeMaterialModelIndex; // +0x668
    uint8_t m_Subdiv;                  // +0x670
    int8_t m_nChangeCount;             // +0x671
    int16_t m_RopeLength;              // +0x672
    uint8_t m_fLockedPoints;           // +0x674
    bool m_bCreatedFromMapFile;        // +0x675
    uint16_t m_nCreatedFromMapPad;     // +0x676
    float m_flScrollSpeed;             // +0x678
    bool m_bStartPointValid;           // +0x67c
    bool m_bEndPointValid;             // +0x67d
    uint16_t m_nPointValidPad;         // +0x67e
    CBaseHandle m_hStartPoint;         // +0x680
    CBaseHandle m_hEndPoint;           // +0x684
    int16_t m_iStartAttachment;        // +0x688
    int16_t m_iEndAttachment;          // +0x68a
    uint32_t m_nRopeTailPad;           // +0x68c
};
static_assert(offsetof(CRopeKeyframe, m_RopeFlags) == 0x640, "CRopeKeyframe::m_RopeFlags");
static_assert(offsetof(CRopeKeyframe, m_hStartPoint) == 0x680, "CRopeKeyframe::m_hStartPoint");
static_assert(offsetof(CRopeKeyframe, m_hEndPoint) == 0x684, "CRopeKeyframe::m_hEndPoint");
static_assert(offsetof(CRopeKeyframe, m_iStartAttachment) == 0x688, "CRopeKeyframe::m_iStartAttachment");
static_assert(offsetof(CRopeKeyframe, m_iEndAttachment) == 0x68a, "CRopeKeyframe::m_iEndAttachment");
static_assert(sizeof(CRopeKeyframe) == 0x690, "CRopeKeyframe size");

// ---- CRopeKeyframeAlias_move_rope (schema server.dll.json: sizeof 0x690, 0 fields, base CRopeKeyframe) ----
class CRopeKeyframeAlias_move_rope : public CRopeKeyframe {
};
static_assert(sizeof(CRopeKeyframeAlias_move_rope) == 0x690, "CRopeKeyframeAlias_move_rope size");
