#pragma once
// src: RTTI CEnvScreenOverlay; schema (work/schemas/server.dll.json: CEnvScreenOverlay 0x4c8, 5 fields, base CPointEntity 0x440);
//      Source SDK env_screenoverlay.cpp. Networked start time / desired overlay as networked variables (networkvar.h);
//      the shared server_env_screen_overlay.h (frozen) declares them as plain fields.
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"
#include "networkvar.h"
#include "w165_entity_input.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

// src: Source 2 string_t (CUtlSymbolLarge): STRING() reads a null symbol as ""
inline const char* STRING(CUtlSymbolLarge str) { return str.m_pString ? str.m_pString : ""; }
// CBaseEntity::GetEntityName(): the identity's name symbol, returned by value
inline CUtlSymbolLarge GetEntityName(const CEntityIdentity* pIdentity) {
    CUtlSymbolLarge name;
    name.m_pString = pIdentity->m_name;
    return name;
}

// Integer value of an input (float and double inputs are truncated).
inline int InputValueInt(const CEntityInputValue& value) {
    if (value.m_nFieldType == FIELD_TYPE_FLOAT32)
        return (int)value.m_flValue;
    if (value.m_nFieldType == FIELD_TYPE_FLOAT64)
        return (int)value.m_dValue;
    return value.m_nValue;
}

#define MAX_SCREEN_OVERLAYS 10

class CEnvScreenOverlay : public CPointEntity {
public:
    typedef CEnvScreenOverlay ThisClass;
    void InputSwitchOverlay(CEntityInputData& inputdata); // src: str "InputSwitchOverlay" (datadesc), server.dll:0x828560

    CUtlSymbolLarge m_iszOverlayNames[MAX_SCREEN_OVERLAYS]; // +0x440
    float m_flOverlayTimes[MAX_SCREEN_OVERLAYS];            // +0x490
    CNetworkVar(float, m_flStartTime);                      // +0x4b8
    CNetworkVar(int32_t, m_iDesiredOverlay);                // +0x4bc
    bool m_bIsActive;                                       // +0x4c0
};
static_assert(offsetof(CEnvScreenOverlay, m_flStartTime) == 0x4b8, "m_flStartTime");
static_assert(sizeof(CEnvScreenOverlay) == 0x4c8, "CEnvScreenOverlay size");
