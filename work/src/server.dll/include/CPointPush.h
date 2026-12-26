#pragma once
// src: RTTI (.?AVCPointPush@@ in server.dll); schema (work/schemas/server.dll.json: CPointPush 0x468 [7 fields],
//      base CPointEntity 0x440); str ("PushThink", "m_bEnabled", "InputEnable", "InputDisable");
//      datadesc registration at server.dll:0x8d6ec0.
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"

void CPointPush_PushThink(); // src: str "PushThink" server.dll:0x8d7a20

class CPointPush : public CPointEntity {
public:
    void InputEnable(inputdata_t& inputdata); // server.dll:0x8d81a0 (137 B)
    void Activate(int nActivateType);         // server.dll:0x8d74d0 (357 B, slot 9)

    bool m_bEnabled; // +0x440 (datadesc "enabled")
    float m_flMagnitude;             // +0x444
    float m_flRadius;                // +0x448
    float m_flInnerRadius;           // +0x44c
    float m_flConeOfInfluence;       // +0x450
    CUtlSymbolLarge m_iszFilterName; // +0x458
    CBaseHandle m_hFilter;           // +0x460
};
static_assert(offsetof(CPointPush, m_bEnabled) == 0x440, "CPointPush::m_bEnabled");
static_assert(offsetof(CPointPush, m_hFilter) == 0x460, "CPointPush::m_hFilter");
static_assert(sizeof(CPointPush) == 0x468, "CPointPush size");
