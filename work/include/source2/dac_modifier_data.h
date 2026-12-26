#pragma once
// DAC_ModifierData_t, one entry of the modifier definitions, as returned by IDACGameManager::FindModifierDefinitionByName.
// src: RTTI .?AUDAC_ModifierData_t@@ (host.dll, sizeof 0x178); layout from the KV3 loader host.dll:0x1b6fa0 and
//      operator= host.dll:0x1d9e70, which name the key next to each member.
#include <stddef.h>
#include <stdint.h>

#include "dac_definitions.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

struct DAC_ModifierData_t : public IDACGameDefinition {
    CUtlString m_strKeyName;                      // +0x008 guess: name; the loader's name argument (0x1b6fca)
    CUtlVector<const char*> m_vecPrecache;        // +0x010 key "precache" (host.dll:0x1b77aa..0x1b78b7)
    CUtlVector<CUtlString> m_vecName;             // +0x028 key "name" (string or per-level array, like the next ones)
    CUtlVector<CUtlString> m_vecIcon;             // +0x040 key "icon"
    CUtlVector<CUtlString> m_vecModelName;        // +0x058 key "modelName"
    CUtlVector<CUtlString> m_vecSoundName;        // +0x070 key "soundName"
    CUtlVector<int32_t> m_vecModelSkin;           // +0x088 key "modelSkin"
    CUtlVector<float> m_vecModelScale;            // +0x0a0 key "modelScale"
    CUtlVector<CUtlString> m_vecProjectileName;   // +0x0b8 key "projectileName"
    CUtlVector<CUtlString> m_vecActivityOverride; // +0x0d0 key "activityOverride"
    CUtlVector<int32_t> m_vecInvisible;           // +0x0e8 key "invisible"
    CUtlVector<int32_t> m_vecRenderOutlineOnly;   // +0x100 key "renderOutlineOnly"
    CUtlVector<int32_t> m_vecTeamInvisible;       // +0x118 key "team_invisible"
    CUtlVector<int32_t> m_vecFrozen;              // +0x130 key "frozen" (host.dll:0x1b74f2)
    CUtlVector<int32_t> m_vecPriority;            // +0x148 key "priority" (host.dll:0x1b75da)
    CUtlVector<int32_t> m_vecHideHealthBar;       // +0x160 key "hideHealthBar" (host.dll:0x1b76c2)

    DAC_ModifierData_t& operator=(const DAC_ModifierData_t& other); // src: host.dll:0x1d9e70 (1668 B, 4 chunks)
};
static_assert(offsetof(DAC_ModifierData_t, m_vecPrecache) == 0x10, "DAC_ModifierData_t::m_vecPrecache");
static_assert(offsetof(DAC_ModifierData_t, m_vecName) == 0x28, "DAC_ModifierData_t::m_vecName");
static_assert(offsetof(DAC_ModifierData_t, m_vecProjectileName) == 0xb8, "DAC_ModifierData_t::m_vecProjectileName");
static_assert(offsetof(DAC_ModifierData_t, m_vecFrozen) == 0x130, "DAC_ModifierData_t::m_vecFrozen");
static_assert(offsetof(DAC_ModifierData_t, m_vecPriority) == 0x148, "DAC_ModifierData_t::m_vecPriority");
static_assert(offsetof(DAC_ModifierData_t, m_vecHideHealthBar) == 0x160, "DAC_ModifierData_t::m_vecHideHealthBar");
static_assert(sizeof(DAC_ModifierData_t) == 0x178, "DAC_ModifierData_t size");
