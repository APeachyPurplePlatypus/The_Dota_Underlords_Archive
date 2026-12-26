#pragma once
// src: RTTI .?AVCDAC_DB_Control_BattlePass@@, constructor client.dll:0x93ea0 (moved out of 0x094400_CDAC_DB_Control_BattlePass.cpp)
#include <stddef.h>

#include "client_panorama_uievent_factories_ext.h" // EventID_t
#include "panorama/panel2d.h"

class CDAC_DB_Control_BattlePass : public panorama::CPanel2D {
public:
    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* value) override;

    void UpdateEvent(EventID_t nEventID);           // src: client.dll:0x94680; guess: name
    bool OnActiveChallengeUpdated(EventID_t nEventID); // src: client.dll:0x945c0 event "DACActiveChallengeUpdated"

    bool m_bManuallyUpdated;
    panorama::CPanel2D* m_pQuestItemContainer; // src: str "QuestItemContainer", stored at 0x0940bf
};
static_assert(offsetof(CDAC_DB_Control_BattlePass, m_pQuestItemContainer) == 0x28, "QuestItemContainer");
