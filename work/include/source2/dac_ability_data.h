#pragma once
// DAC_AbilityData_t, the definition of an ability (moved here from server_abilities.h, so that client sources can use it).
// src: RTTI .?AUDAC_AbilityData_t@@; IDACGameManager slots 15 and 16 return it.
#include <stddef.h>
#include <stdint.h>

#include "dac_definitions.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

struct KeyValues3;

// ---- Source 2 CUtlVector slice with per-level clamped lookup ----
template <class T>
struct CDAC_AbilityLevelArray : public CUtlVector<T> {
    CDAC_AbilityLevelArray() : CUtlVector<T>() {}

    T GetForLevel(int32_t nLevel) const {
        int32_t nIdx = nLevel - 1;
        if (this->m_Size == 0) {
            return static_cast<T>(0);
        }
        int32_t nMax = this->m_Size - 1;
        const int32_t& rIdx = (nIdx >= nMax) ? nMax : nIdx;
        if (rIdx < 0) {
            return this->m_Memory.m_pMemory[0];
        }
        return this->m_Memory.m_pMemory[rIdx];
    }
};
static_assert(sizeof(CDAC_AbilityLevelArray<int32_t>) == 0x18, "CDAC_AbilityLevelArray size");

// ---- DAC_AbilityData_t (RTTI .?AUDAC_AbilityData_t@@ : IDACGameDefinition, sizeof 0xf8) ----
struct DAC_AbilityData_t : public IDACGameDefinition {
    // src: server.dll:0x0c9440 and host.dll:0x1dc7b0 initialize the id, names and eight vectors.
    DAC_AbilityData_t() : m_nAbilityID(0) {}

    DAC_AbilityData_t& operator=(const DAC_AbilityData_t& other); // src: host.dll:0x1d9710 (961 B)

    virtual ~DAC_AbilityData_t() = default; // vtable @ +0x00 (server.dll:0xd1ff80, host.dll:0x33cc58)

    int32_t m_nAbilityID;                       // +0x08
    // +0x0c is padding: operator= (host.dll:0x1d9710) does not copy it and the loader (host.dll:0x1b3920) never writes it.
    KeyValues3* m_pKVData;                      // +0x10 guess: name, as in DACItemDef (dac_definitions.h); client.dll:0x2240b2 reads "cooldown" and "underlord_id" from it
    CUtlString m_pszAbilityName;                // +0x18 (host.dll:0x1d9710 / 0x1deb20 confirm CUtlString)
    CUtlString m_pszClassName;                  // +0x20 (host.dll:0x1d9710 / 0x1deb20 confirm CUtlString)
    // The keys are read by the loader host.dll:0x1b3950..0x1b3aac ("maxLevel", "hidden", "hide_if_disabled", "three_star", "stub",
    // "ultimate", "disabled", "stealable" in this order).
    int32_t m_nMaxLevel;                        // +0x28
    bool m_bHidden;                             // +0x2c
    bool m_bHideIfDisabled;                     // +0x2d
    bool m_bThreeStar;                          // +0x2e an ability of the upgraded unit
    bool m_bStub;                               // +0x2f
    bool m_bUltimate;                           // +0x30
    bool m_bDisabled;                           // +0x31
    bool m_bStealable;                          // +0x32
    CDAC_AbilityLevelArray<int32_t> m_vecCastRange;     // +0x38
    CDAC_AbilityLevelArray<float> m_vecCastPoint;       // +0x50
    CDAC_AbilityLevelArray<int32_t> m_vecManaCost;      // +0x68
    CDAC_AbilityLevelArray<int32_t> m_vecDamage;        // +0x80
    CDAC_AbilityLevelArray<float> m_vecCooldown;        // +0x98
    CDAC_AbilityLevelArray<float> m_vecChannelTime;     // +0xb0 key "channelTime" (host.dll:0x1b3de9)
    CDAC_AbilityLevelArray<float> m_vecAnimationLength; // +0xc8 key "animationlength" (host.dll:0x1b3e22)
    CUtlVector<const char*> m_vecPrecache;              // +0xe0 8-byte elements (host.dll:0x1d9710 / 0x1deb20)

    int32_t GetDamageForLevel(int32_t nLevel) const { return m_vecDamage.GetForLevel(nLevel); }
    int32_t GetManaCostForLevel(int32_t nLevel) const { return m_vecManaCost.GetForLevel(nLevel); }
    float GetCooldownForLevel(int32_t nLevel) const { return m_vecCooldown.GetForLevel(nLevel); }
    int32_t GetCastRangeForLevel(int32_t nLevel) const { return m_vecCastRange.GetForLevel(nLevel); }
    float GetChannelTimeForLevel(int32_t nLevel) const { return m_vecChannelTime.GetForLevel(nLevel); }
    float GetCastPointForLevel(int32_t nLevel) const { return m_vecCastPoint.GetForLevel(nLevel); }
};
static_assert(offsetof(DAC_AbilityData_t, m_nAbilityID) == 0x08, "DAC_AbilityData_t::m_nAbilityID");
static_assert(offsetof(DAC_AbilityData_t, m_vecCastRange) == 0x38, "DAC_AbilityData_t::m_vecCastRange");
static_assert(offsetof(DAC_AbilityData_t, m_vecCastPoint) == 0x50, "DAC_AbilityData_t::m_vecCastPoint");
static_assert(offsetof(DAC_AbilityData_t, m_vecManaCost) == 0x68, "DAC_AbilityData_t::m_vecManaCost");
static_assert(offsetof(DAC_AbilityData_t, m_vecDamage) == 0x80, "DAC_AbilityData_t::m_vecDamage");
static_assert(offsetof(DAC_AbilityData_t, m_vecCooldown) == 0x98, "DAC_AbilityData_t::m_vecCooldown");
static_assert(offsetof(DAC_AbilityData_t, m_vecChannelTime) == 0xb0, "DAC_AbilityData_t::m_vecChannelTime");
static_assert(sizeof(DAC_AbilityData_t) == 0xf8, "DAC_AbilityData_t size");
