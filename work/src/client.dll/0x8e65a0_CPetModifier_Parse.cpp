// src: RTTI (.?AVCPetModifier@@ in client.dll:0x8e65a0, server.dll:0x99a120);
//      str "pickup_item", "strange_type", "skin", "ingame_scale", "loadout_scale",
//          "levelup_rule", "nothing", "killeater", "compendiumlevel",
//          "compendium_event_id", "supports_coop_teleport", "loadout_default_offset", "0 0 0";
//      Source SDK UTIL_StringToFloatArray (game/shared/util_shared.cpp) inlined under /Ob3.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_asset_modifier_types.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLenInChars);
__declspec(dllimport) float V_atofloat32(const char* pString);
}

// Verbatim Source SDK 2013 UTIL_StringToFloatArray (game/shared/util_shared.cpp)
static void UTIL_StringToFloatArray(float* pVector, int count, const char* pString) {
    char* pstr;
    char* pfront;
    char tempString[128];
    int j;

    _V_strncpy(tempString, pString, sizeof(tempString));
    pstr = pfront = tempString;

    for (j = 0; j < count; j++) {
        pVector[j] = V_atofloat32(pfront);
        while (*pstr && *pstr <= ' ') pstr++;
        if (!*pstr) break;
        while (*pstr && *pstr > ' ') pstr++;
        if (!*pstr) break;
        pstr++;
        pfront = pstr;
    }

    for (j++; j < count; j++) {
        pVector[j] = 0.0f;
    }
}

static inline void UTIL_StringToVector(float* pVector, const char* pString) {
    UTIL_StringToFloatArray(pVector, 3, pString);
}

// src: client.dll .data 0x10a3cd0..0x10a3ce8 / server.dll .data 0x11eaa98..0x11eaab0
static const char* s_pszPetLevelupRuleNames[3] = {
    "nothing",
    "killeater",
    "compendiumlevel",
};

// src: guess - look up pet levelup_rule enum index by name
static int FindPetLevelupRule(const char* pszRule) {
    if (pszRule && *pszRule) {
        for (int i = 0; i < 3; ++i) {
            if (V_stricmp_fast(pszRule, s_pszPetLevelupRuleNames[i]) == 0)
                return i;
        }
    }
    return 0;
}

// client.dll:0x8e65a0 (544 B)
void CPetModifier::Parse(KeyValues* pDefinition) {
    m_sPickupItem = m_pKV->GetString("pickup_item", nullptr);
    m_nStrangeType = m_pKV->GetInt("strange_type", -1);
    m_nSkin = m_pKV->GetInt("skin", 0);
    m_flIngameScale = m_pKV->GetFloat("ingame_scale", 1.0f);
    m_flLoadoutScale = m_pKV->GetFloat("loadout_scale", 1.0f);
    m_nLevelupRule = FindPetLevelupRule(m_pKV->GetString("levelup_rule", ""));
    m_nCompendiumEventID = m_pKV->GetInt("compendium_event_id", 0);
    m_bSupportsCoopTeleport = m_pKV->GetInt("supports_coop_teleport", 0) != 0;
    UTIL_StringToVector(m_vecLoadoutDefaultOffset, m_pKV->GetString("loadout_default_offset", "0 0 0"));
}
