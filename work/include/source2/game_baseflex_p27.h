#pragma once
// src: schema (work/schemas/server.dll.json: CBaseFlex 0x838, m_flLastFlexAnimationTime +0x824);
//      verified against server.dll:0x7e99c0 (3ch 203 B) via /GL + /LTCG.
// Standalone Source 2 server CBaseFlex animation-throttle helper header
// (reads frozen server_entities.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero pad virtuals, zero disguised filler arrays).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"

struct CFlexAnimRequest {
    void* m_pOwner; // +0x00
    void* m_pScene; // +0x08
};
static_assert(offsetof(CFlexAnimRequest, m_pScene) == 0x08, "CFlexAnimRequest::m_pScene");

extern bool IsFlexSceneActive(void* pScene);             // src: server.dll:0xb06d50
extern float GetFlexAnimInterval(CBaseFlex* pFlexEnt);   // src: server.dll:0x6f4bc0

class CBaseFlexOps : public CBaseFlex {
public:
    bool ShouldThrottleFlexAnim(const CFlexAnimRequest* pRequest); // server.dll:0x7e99c0 (3ch, 203 B)
};
static_assert(sizeof(CBaseFlexOps) == sizeof(CBaseFlex), "CBaseFlexOps size");
static_assert(offsetof(CBaseFlexOps, m_flLastFlexAnimationTime) == 0x824, "CBaseFlexOps::m_flLastFlexAnimationTime");
