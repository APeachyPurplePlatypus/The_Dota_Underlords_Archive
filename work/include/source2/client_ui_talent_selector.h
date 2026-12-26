#pragma once
// src: RTTI (.?AVCDAC_UI_TalentSelector@@ in client.dll:0x21e2b0)
// Canonical Source 2 CDAC_UI_TalentSelector header (reads gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"
#include "client_player_slot.h"
#include "panorama/panel2d.h"

class CDAC_UI_TalentSelector : public panorama::CPanel2D {
public:
    virtual ~CDAC_UI_TalentSelector() override; // src: client.dll:0x21e2b0

    bool OnPublicPlayerStateUpdated(PlayerSlot_t playerSlot); // src: client.dll:0x21eec0 event "DACPublicPlayerStateUpdated"

    uint64_t m_Unk20; // +0x20 not read yet
    uint64_t m_Unk28; // +0x28 not read yet
    CUtlVectorMemAlloc<void*> m_vecTalents; // +0x30..+0x48
};
static_assert(offsetof(CDAC_UI_TalentSelector, m_vecTalents) == 0x30, "CDAC_UI_TalentSelector::m_vecTalents");
static_assert(sizeof(CDAC_UI_TalentSelector) == 0x48, "CDAC_UI_TalentSelector size");
