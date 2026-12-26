#pragma once
// src: RTTI (.?AVCPathKeyFrame@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPathKeyFrame 0x490 [8 fields], base CLogicalEntity);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPathKeyFrame header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

class CKeyFrameByNameIterator {
public:
    CKeyFrameByNameIterator(
        CBaseEntity* pStart,
        const char* const* ppName,
        CBaseEntity* pSearchingEnt,
        CBaseEntity* pActivator,
        CBaseEntity* pCaller,
        void* pExtra,
        int32_t nFlags); // src: server.dll:0xb1ca70
    CBaseEntity* Next(); // src: server.dll:0xb2a500

    uint64_t m_aIterFields[8]; // +0x00..+0x40
};
static_assert(sizeof(CKeyFrameByNameIterator) == 0x40, "CKeyFrameByNameIterator size");

class CPathKeyFrame;

void Server_PathKeyFrameLink(CPathKeyFrame* pSelf);       // src: server.dll:0x897fc0

struct datamap_t;
// ---- CPathKeyFrame (schema server.dll.json: sizeof 0x490, 8 fields, base CLogicalEntity) ----
class CPathKeyFrame : public CLogicalEntity {
public:
    static datamap_t m_DataMap; // src: server.dll:0x11be768 (the map the recorded data description of CPathKeyFrame fills; named by its entity class info)
    void Activate(int nActivateType) override; // slot 9; server.dll:0x897f10 (161 B)
    void Spawn(CEntityKeyValues* pKeyValues); // server.dll:0x897dd0 (316 B, slot 7)
    void SetKeyAngles(QAngle angles); // public Source SDK; inlined into Spawn

    Vector m_Origin;            // +0x440..+0x44c
    QAngle m_Angles;            // +0x44c..+0x458
    float m_qAngle[4];          // +0x458..+0x468
    const char* m_iNextKey;     // +0x468
    float m_flNextTime;         // +0x470
    uint32_t m_nAlign474;       // +0x474
    CPathKeyFrame* m_pNextKey;  // +0x478
    CPathKeyFrame* m_pPrevKey;  // +0x480
    float m_flSpeed;            // +0x488
    uint32_t m_nAlign48c;       // +0x48c
};
static_assert(offsetof(CPathKeyFrame, m_Origin) == 0x440, "CPathKeyFrame::m_Origin");
static_assert(offsetof(CPathKeyFrame, m_iNextKey) == 0x468, "CPathKeyFrame::m_iNextKey");
static_assert(offsetof(CPathKeyFrame, m_pNextKey) == 0x478, "CPathKeyFrame::m_pNextKey");
static_assert(offsetof(CPathKeyFrame, m_pPrevKey) == 0x480, "CPathKeyFrame::m_pPrevKey");
static_assert(offsetof(CPathKeyFrame, m_flSpeed) == 0x488, "CPathKeyFrame::m_flSpeed");
static_assert(sizeof(CPathKeyFrame) == 0x490, "CPathKeyFrame size");
