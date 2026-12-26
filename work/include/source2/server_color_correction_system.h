#pragma once
// src: RTTI .?AVCColorCorrectionSystem@@; public Source SDK game/server/colorcorrection.cpp.
#include "source2/server_entities.h"

class CColorCorrectionSystem {
public:
    void LevelInitPostEntity(); // server.dll:0x8082e0 (316 B, slot 15)
    void InitMasterController(); // server.dll:0x8081d0; public Source SDK colorcorrection.cpp

    uint8_t m_aGameSystem[0x24];     // +0x00 // RULE-EXCEPTION: filler-member, the game system and event listener bases
    CBaseHandle m_hMasterController; // +0x24
};
extern CColorCorrectionSystem* g_pColorCorrectionSystem; // src: server.dll:0x126e620
