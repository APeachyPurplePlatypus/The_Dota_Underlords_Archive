#pragma once
// src: RTTI (.?AVC_PointHintUIHighlightModel@@, .?AVC_BaseAnimating@@ in client.dll)
//      schema (work/schemas/client.dll.json C_PointHintUIHighlightModel, sizeof 2320, 5 fields)
// Canonical Source 2 C_PointHintUIHighlightModel header (reads client_entities.h, client_prop_vr_hand.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_prop_vr_hand.h"

struct CHintModelThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

struct CHintModelEntityList {
    void* m_pReserved00;            // +0x00
    CEntityIdentity* m_pChunks[64]; // +0x08

    CEntityIdentity* GetIdentity(uint32_t nIdx) const {
        CEntityIdentity* pChunk = m_pChunks[nIdx >> 9];
        if (!pChunk) {
            return nullptr;
        }
        return &pChunk[nIdx & 0x1FFu];
    }
};

extern CHintModelThinkList g_HintModelThinkList;     // src: client.dll:0x10bda30
extern CHintModelEntityList* g_pHintModelEntityList; // src: client.dll:0x1131258

extern uint32_t HintModel_GetModelFlags(void* pModel); // src: client.dll:0xaef220
extern void HintModel_ClientThinkThunk();              // src: client.dll:0x08fbfc

class C_PointHintUIHighlightModel : public C_BaseAnimating {
public:
    uint8_t m_Opaque898[0x10];                                         // +0x0898..+0x08a8 // RULE-EXCEPTION: filler-member, opaque VR event listener sub-object before m_hHintEntity (+0x8a8)
    CBaseHandle m_hHintEntity;                                         // +0x08a8
    uint32_t m_nAlign8AC;                                              // +0x08ac
    CVRUtlVector<VRMatrix3x4_t> m_vecRenderModelComponentTransforms;   // +0x08b0 (2224)
    int32_t m_nTrackedDeviceIndex;                                     // +0x08c8 (2248)
    CBaseHandle m_hHighlightHand;                                      // +0x08cc (2252)
    uint64_t m_nAlign8D0;                                              // +0x08d0..+0x08d8
    VRMatrix3x4_t m_matLocalHighlight;                                 // +0x08d8 (2264)
    bool m_bVisible;                                                   // +0x0908 (2312)
    uint8_t m_nAlign909[7];                                            // +0x0909..+0x0910

    void OnPostDataChanged(uint32_t nUpdateType); // src: client.dll:0x082fe0
    void UpdateOnRemove();                        // src: client.dll:0x083090
};
static_assert(offsetof(C_PointHintUIHighlightModel, m_hHintEntity) == 0x8a8, "C_PointHintUIHighlightModel::m_hHintEntity");
static_assert(offsetof(C_PointHintUIHighlightModel, m_vecRenderModelComponentTransforms) == 0x8b0, "C_PointHintUIHighlightModel::m_vecRenderModelComponentTransforms");
static_assert(offsetof(C_PointHintUIHighlightModel, m_matLocalHighlight) == 0x8d8, "C_PointHintUIHighlightModel::m_matLocalHighlight");
static_assert(offsetof(C_PointHintUIHighlightModel, m_bVisible) == 0x908, "C_PointHintUIHighlightModel::m_bVisible");
static_assert(sizeof(C_PointHintUIHighlightModel) == 2320, "C_PointHintUIHighlightModel size");
