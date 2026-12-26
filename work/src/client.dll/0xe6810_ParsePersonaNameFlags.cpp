// src: str "dac_persona", "dac_player_slot_persona" (panorama localization arguments registered at client.dll:0xe5c1f and
//      0xe5c53 with this function as the parser of the text behind the argument name)
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // tier0
__declspec(dllimport) void V_SplitString(const char* pString, const char* pSeparator,
                                         CUtlVector<char*, CUtlMemory<char*, int>>& outStrings); // vstdlib

// guess: names. One option of a persona argument, as in "{s:dac_persona:nl:nick}".
struct PersonaNameOption_t {
    const char* m_pszName;
    int32_t m_nNameLength;
    int32_t m_nFlags;
    bool m_bClearFlags; // the option removes its flags instead of adding them
};

static const PersonaNameOption_t s_PersonaNameOptions[] = { // src: client.dll:0xd12c70
    {"nl", 2, 0x01, true},
    {"nt", 2, 0x02, true},
    {"nc", 2, 0x04, true},
    {"nick", 4, 0x20, false},
    {"b", 1, 0x03, true},
    {"dp", 2, 0x40, false},
};

static const int PERSONA_NAME_DEFAULT_FLAGS = 0x07; // guess: name

// client.dll:0xe6810; guess: name
int ParsePersonaNameFlags(const char* pszOptions, int nUnused) { // guess: type of the second parameter, which only has its home slot
    int nFlags = PERSONA_NAME_DEFAULT_FLAGS;
    CUtlVector<char*, CUtlMemory<char*, int>> vecOptions;
    V_SplitString(pszOptions, ":", vecOptions);
    for (const char* pszOption : vecOptions) {
        CUtlString strOption(pszOption);
        for (int i = 0; i < static_cast<int>(sizeof(s_PersonaNameOptions) / sizeof(s_PersonaNameOptions[0])); ++i) {
            const PersonaNameOption_t& option = s_PersonaNameOptions[i];
            if (V_stricmp_fast(option.m_pszName, strOption.Get()) == 0) {
                if (option.m_bClearFlags)
                    nFlags &= ~option.m_nFlags;
                else
                    nFlags |= option.m_nFlags;
                break;
            }
        }
    }
    for (int i = 0; i < vecOptions.Count(); ++i)
        g_pMemAlloc->Free(vecOptions[i]);
    return nFlags;
}
