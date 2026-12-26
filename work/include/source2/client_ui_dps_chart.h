#pragma once
// src: RTTI .?AVCDAC_UI_DPSChart@@ (vtable client.dll:0xd2a780), constructor client.dll:0x13cca0, factory 0x13c1c0
//      (0x80 bytes); the constructor builds a CMsgCombatMetersSnapshot (vtable 0xdb5bd8) at +0x40.
// The includer adds the generated dac_gamemessages.pb.h to its include path (/I work/protos/gen).
#include <stddef.h>
#include <stdint.h>

#include "dac_gamemessages.pb.h"
#include "source2/panorama/panel2d.h"

class CDAC_UI_DPSChart : public panorama::CPanel2D {
public:
    CDAC_UI_DPSChart(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x13cca0
    bool BSetProperty(panorama::CPanoramaSymbol name, const char* value) override; // src: client.dll:0x13d2a0

    // Handlers registered by the constructor. guess: names, from the class each one selects
    bool OnShowPlayerBattleStats(); // src: client.dll:0x13d580
    bool OnShowEnemyBattleStats();  // src: client.dll:0x13d6c0

    // src: str - "DPSChartContainerPlayer" and "DPSChartContainerEnemy" in ctor 0x13cca0.
    panorama::CPanel2D* m_pPlayer;       // +0x20
    panorama::CPanel2D* m_pEnemy;        // +0x28
    bool m_bUnk30;                       // +0x30
    enum ChartType { DPS, DamageDealt, DamageTaken, HealingDone, Kills, DisableDone };
    ChartType m_chartType;               // +0x34
    bool m_bUnk38;                       // +0x38 constructor true
    int32_t m_nUnk3C;                    // +0x3c constructor 0
    CMsgCombatMetersSnapshot m_Snapshot; // +0x40 guess: name
    int32_t m_nUnk78;                    // +0x78 constructor 0
};
static_assert(offsetof(CDAC_UI_DPSChart, m_chartType) == 0x34, "chart type");
static_assert(offsetof(CDAC_UI_DPSChart, m_Snapshot) == 0x40, "CDAC_UI_DPSChart::m_Snapshot");
static_assert(offsetof(CDAC_UI_DPSChart, m_nUnk78) == 0x78, "CDAC_UI_DPSChart::m_nUnk78");
static_assert(sizeof(CDAC_UI_DPSChart) == 0x80, "CDAC_UI_DPSChart size");
