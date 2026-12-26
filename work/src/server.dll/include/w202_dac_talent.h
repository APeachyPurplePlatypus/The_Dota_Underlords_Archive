#pragma once
// src: RTTI CDAC_Talent (COL server.dll:0x1000d48, vtable 0xde5dd8); schema CDAC_Talent (sizeof 0x68: m_nPlayerSlot +0x48,
//      m_nTeam +0x4c, m_bForceActive +0x50, m_uItemDef +0x54); factory CTalentFactory<CDAC_Talent> (server.dll:0x3674a0)
//      gives the constructor defaults; KV keys of slot 16 (server.dll:0x34cd70) name the auto-apply members.
// The frozen work/include/source2/server_dac_talent.h declares +0x08..+0x47 as opaque words; the members are named here
// from the KeyValues keys that fill them and from the slot 6/7 apply path (server.dll:0x34caa0) that reads them.

#include "../../../include/source2/tier1/kv3.h"

// tier1 KeyValues (Source 2): only the members this TU calls.
class KeyValues {
public:
    int GetInt(const char* pszKeyName, int nDefaultValue);                    // src: server.dll:0xbe0a50
    const char* GetString(const char* pszKeyName = nullptr, const char* pszDefaultValue = "",
                          char* pszOut = nullptr, size_t nMaxLen = 0);          // src: server.dll:0xbe0c60
    KeyValues* FindKey(const char* pszKeyName, bool bCreate = false);         // src: server.dll:0xbe03b0
};

// tier1 CSplitString (public/tier1/strtools.h): splits a copy of pString at pSeparator into a vector of tokens.
class CSplitString : public CUtlVectorKV3<char*> {
public:
    CSplitString(const char* pString, const char* pSeparator); // src: server.dll:0xbf5810
    ~CSplitString();                                           // src: server.dll:0xbf5840

private:
    char* m_szBuffer; // +0x18 the token storage
};
static_assert(sizeof(CSplitString) == 0x20, "CSplitString size");

// src: str "EUnitKeyword_%s" (server.dll:0x230640 builds the enumerator name from a keyword string and returns its value)
enum EUnitKeyword : int;
EUnitKeyword FUN_230640(const char* pszKeyword);

struct CTalentDefInfo;

class CDAC_Talent {
public:
    virtual const void* Schema_DynamicBinding(); // slot 0 (server.dll:0x2de990)

    void LoadKV(); // vtable slot 16 (+0x80, server.dll:0x34cd70); slot 3 (0x34ca20) calls it after storing the def

    int32_t m_nAutoApplyTeam;                          // +0x08 1 "affects_friendly_team", 2 "affects_enemy_team"; factory default 3
    bool m_bAffectsRandomUnit;                         // +0x0c "affects_random_unit"
    bool m_bAutoApplyModifier;                         // +0x0d set once "auto_apply_modifier" names a modifier
    bool m_bApplyAfterKeywords;                        // +0x0e "apply_after_keywords" (default 1); slots 6/7 pick the pass
    bool m_bAffectsUnderlord;                          // +0x0f "affects_underlord"
    CUtlStringKV3 m_strAutoApplyModifierName;          // +0x10 "modifier_name"
    CUtlVectorKV3<EUnitKeyword> m_vecAffectedKeywords; // +0x18 "affects_units_with_keyword" (comma-separated)
    CUtlVectorKV3<int32_t> m_vecAffectedEntIndices;    // +0x30 guess: 0x34caa0 applies only to units whose
                                                       //        CDAC_NPC::m_nEntIndex is in it (when it is non-empty)
    uint8_t m_nPlayerSlot;                             // +0x48 schema
    int32_t m_nTeam;                                   // +0x4c schema
    bool m_bForceActive;                               // +0x50 schema
    uint32_t m_uItemDef;                               // +0x54 schema
    KeyValues* m_pTalentKV;                            // +0x58 the talent item definition's KeyValues
    CTalentDefInfo* m_pDef;                            // +0x60 the talent item definition
};
static_assert(offsetof(CDAC_Talent, m_strAutoApplyModifierName) == 0x10, "m_strAutoApplyModifierName");
static_assert(offsetof(CDAC_Talent, m_vecAffectedEntIndices) == 0x30, "m_vecAffectedEntIndices");
static_assert(offsetof(CDAC_Talent, m_nPlayerSlot) == 0x48, "m_nPlayerSlot");
static_assert(offsetof(CDAC_Talent, m_pTalentKV) == 0x58, "m_pTalentKV");
static_assert(sizeof(CDAC_Talent) == 0x68, "CDAC_Talent size");
