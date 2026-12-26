#pragma once
// src: RTTI (.?AVCDAC_HUD_RankDisplay@@, .?AVCPanel2D@panorama@@ in client.dll:0x0f1d90)
// Canonical Source 2 CDAC_HUD_RankDisplay header (reads panorama_panel2d.h & gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"
#include "gameeventmanager.h"

class CDacHudRankDisplayBase : public panorama::CPanel2D {
public:
    virtual ~CDacHudRankDisplayBase(); // src: client.dll:0xaf5df0
};
static_assert(sizeof(CDacHudRankDisplayBase) == 0x20, "CDacHudRankDisplayBase size");

class CDAC_HUD_RankDisplay : public CDacHudRankDisplayBase {
public:
    CUtlVectorMemAlloc<void*> m_vecRanks; // +0x20..+0x38

    ~CDAC_HUD_RankDisplay() override; // src: client.dll:0x0f1d90
};
static_assert(offsetof(CDAC_HUD_RankDisplay, m_vecRanks) == 0x20, "CDAC_HUD_RankDisplay::m_vecRanks");
static_assert(sizeof(CDAC_HUD_RankDisplay) == 0x38, "CDAC_HUD_RankDisplay size");
