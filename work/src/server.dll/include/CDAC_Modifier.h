// src: schema CDAC_Modifier (work/schemas/server.dll.json, size 2112); fields at their schema offsets.
// The four zero-span flag members at offset 0 are omitted (not read by anything using this header).
#pragma once
#include <stdint.h>
#include <stddef.h>

class KeyValues {
public:
    int GetInt(const char* pKeyName, int nDefault); // src: FUN_be0a50
    float GetFloat(const char* pKeyName, float flDefault); // src: FUN_be0910
};

class CDAC_Modifier {
public:
    uint8_t m_bProvidedByAura[32];
    uint64_t m_class;
    uint64_t m_classToken;
    char m_szModifierAura[16];
    int32_t m_iIndex;
    float m_flCreationTime;
    int32_t m_iCreationFrame;
    float m_flLastAppliedTime;
    float m_flDuration;
    float m_flDieTime;
    uint32_t m_hCaster;
    uint32_t m_hAbility;
    uint32_t m_hParent;
    uint32_t m_hAuraOwner;
    int32_t m_iStackCount;
    int16_t m_iAuraSearchTeam;
    int16_t m_iAuraSearchType;
    int32_t m_iAuraSearchFlags;
    int32_t m_iAuraRadius;
    int32_t m_iTeam;
    int32_t m_iAttributes;
    int32_t m_iSynergyLevel;
    int32_t m_iSynergyKeyword;
    uint8_t m_iPaddingToMakeSchemaHappy2[3];
    bool m_bPurgedDestroy;
    float m_flPreviousTick;
    float m_flThinkInterval;
    float m_flThinkTimeAccumulator;
    uint8_t m_iParticles[1960];
};
static_assert(sizeof(CDAC_Modifier) == 0x840, "schema size");
