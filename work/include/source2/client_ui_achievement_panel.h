#pragma once
// src: RTTI .?AVCDAC_UI_AchievementPanel@@ (vtable client.dll:0xd0d848), factory client.dll:0x9f200 (0x48 bytes)
#include <stddef.h>
#include <stdint.h>

#include "dac_event_ids.h"
#include "panorama/panel2d.h"
#include "tier1/utlstring.h"

class CDAC_UI_AchievementPanel : public panorama::CPanel2D {
public:
    bool ClaimAchievement();           // src: client.dll:0xa0050 event "DACClaimAchievement", str "CDAC_UI_AchievementPanel::ClaimAchievement"
    void Update();                     // src: client.dll:0xa00e0; guess: name
    static void ClaimTutorialBanner(); // src: client.dll:0x1ba810, str "CDAC_UI_AchievementPanel::ClaimTutorialBanner"

    uint32_t m_nUnk20;         // +0x20
    uint16_t m_nUnk24;         // +0x24
    void* m_pUnk28;            // +0x28
    uint32_t m_nUnk30;         // +0x30
    bool m_bUnk34;             // +0x34
    alignas(4) EventClaimID_t m_nClaimID; // +0x38 str "claimID" (client.dll:0x9ff30)
    CUtlString m_sDescription; // +0x40 str "description" (client.dll:0x9ff30)
};
static_assert(offsetof(CDAC_UI_AchievementPanel, m_nClaimID) == 0x38, "CDAC_UI_AchievementPanel::m_nClaimID");
static_assert(sizeof(CDAC_UI_AchievementPanel) == 0x48, "CDAC_UI_AchievementPanel size");
