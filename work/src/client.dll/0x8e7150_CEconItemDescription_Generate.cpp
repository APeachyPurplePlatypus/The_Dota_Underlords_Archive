// src: RTTI .?AVCEconItemDescription@@ (client.dll:0xeba2a0), the VPROF names of the functions; public TF2 econ_item_description.cpp.
#define SOURCE2_NO_GLOBAL_NEW
#define CLIENT_DLL
#include "source2/econ_item_description.h"
#include "source2/econ_item_tools.h"
#include "source2/tier0/bufferstring_growable.h"
#include "source2/tier0/vprof.h"

// client.dll:0x8db910 (41 B)
void CLocalizationProvider::ConstructString(CBufferString* pOut, const char* pszFormat, int nArgs, ...) const {
    va_list argList;
    va_start(argList, nArgs);
    m_pLocalize->ConstructStringVArgs(pOut, pszFormat, nArgs, argList, false);
    va_end(argList);
}

// client.dll:0x8e7150 (588 B)
void CEconItemDescription::GenerateDescriptionLines(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem) {
    VPROF_BUDGET("CEconItemDescription::GenerateDescriptionLines()", "Econ Description");

    m_vecDescLines.Purge();
    m_unLineCount = 0;

    Generate_ItemName(pLocalizationProvider, pEconItem);
    Generate_ItemLimitedUseCount(pLocalizationProvider, pEconItem);
    Generate_ItemOwnedCount(pLocalizationProvider, pEconItem);
    Generate_ItemUsedBy(pLocalizationProvider, pEconItem);
    Generate_CraftTag(pLocalizationProvider, pEconItem);
    Generate_VisibleAttributes(pLocalizationProvider, pEconItem);
    Generate_UsageLevelRequirement(pLocalizationProvider, pEconItem);
    Generate_ItemLevelDesc(pLocalizationProvider, pEconItem);
    Generate_QualityDesc(pLocalizationProvider, pEconItem);
    Generate_GiftedBy(pLocalizationProvider, pEconItem);
    Generate_DynamicRecipe(pLocalizationProvider, pEconItem);
    Generate_StrangifyTarget(pLocalizationProvider, pEconItem);
    Generate_Styles(pLocalizationProvider, pEconItem);
    Generate_LootListDesc(pLocalizationProvider, pEconItem);
    Generate_ItemSetDesc(pLocalizationProvider, pEconItem);
    Generate_ItemDesc(pLocalizationProvider, pEconItem);
    Generate_ExpirationDesc(pLocalizationProvider, pEconItem);
    Generate_FlagsAttributes(pLocalizationProvider, pEconItem);
}

// client.dll:0x8e9770 (536 B)
void CEconItemDescription::Generate_CraftTag(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem) {
    VPROF_BUDGET("CEconItemDescription::Generate_CraftTag()", "Econ Description");

    static CSchemaAttributeDefHandle pAttrDef_MakersMarkId("makers mark id");

    uint32_t unMakersMarkId;
    if (FindAttribute(pEconItem, pAttrDef_MakersMarkId, &unMakersMarkId)) {
        AddAttributeDescription(pLocalizationProvider, pAttrDef_MakersMarkId, unMakersMarkId, NUM_ATTRIB_COLORS);
    }
}

// client.dll:0x8ed780 (548 B)
void CEconItemDescription::Generate_UsageLevelRequirement(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem) {
    VPROF_BUDGET("CEconItemDescription::Generate_UsageLevelRequirement()", "Econ Description");

    static CSchemaAttributeDefHandle pAttrDef_UsageLevelRequirement("usage level requirement");

    uint32_t unLevelRequirement = 0;
    if (FindAttribute(pEconItem, pAttrDef_UsageLevelRequirement, &unLevelRequirement)) {
        AddAttributeDescription(pLocalizationProvider, pAttrDef_UsageLevelRequirement, unLevelRequirement, NUM_ATTRIB_COLORS);
    }
}

// client.dll:0x8ed560 (540 B)
void CEconItemDescription::Generate_Painted(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem) {
    static CSchemaAttributeDefHandle pAttrDef_PaintEffect("Paint Effect");

    float flPaintEffect;
    if (pAttrDef_PaintEffect && FindAttribute_UnsafeBitwiseCast<uint32_t>(pEconItem, pAttrDef_PaintEffect, &flPaintEffect)) {
        if (flPaintEffect == 1.0f) {
            LocalizedAddDescLine(pLocalizationProvider, "Econ_Paint_Effect_Oscillating", 1, kDescLineFlag_Misc, nullptr, g_unDefaultDescSortKey);
        } else if (flPaintEffect == 2.0f) {
            LocalizedAddDescLine(pLocalizationProvider, "Econ_Paint_Effect_Position", 1, kDescLineFlag_Misc, nullptr, g_unDefaultDescSortKey);
        } else if (flPaintEffect == 3.0f) {
            LocalizedAddDescLine(pLocalizationProvider, "Econ_Paint_Effect_LowHealthWarning", 1, kDescLineFlag_Misc, nullptr, g_unDefaultDescSortKey);
        }
    }
}

// client.dll:0x8ef480 (460 B)
void CEconItemDescription::Generate_ItemLimitedUseCount(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem) {
    VPROF_BUDGET("CEconItemDescription::Generate_ItemLimitedUseCount()", "Econ Description");

    const CEconItemDefinition* pItemDef = pEconItem->GetItemDefinition();
    if (!pItemDef) {
        return;
    }
    const IEconTool* pTool = pItemDef->m_pTool;
    if (!pTool || !pTool->ShouldDisplayQuantity(pEconItem)) {
        return;
    }
    const uint32_t unQuantity = pEconItem->GetID().m_ulID ? static_cast<uint16_t>(pEconItem->GetQuantity()) : pEconItem->GetItemDefinition()->m_nDefaultDropQuantity;

    AddDescLine(CConstructLocalizedString(pLocalizationProvider, pLocalizationProvider->Find("#Attrib_LimitedUse"), unQuantity), 8,
                kDescLineFlag_LimitedUse, nullptr, g_unDefaultDescSortKey);
}

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
__declspec(dllimport) char* _V_strncat(char* pDest, const char* pSrc, size_t destBufferSize, int maxCharsToCopy);
}

// public TF2 GenerateLocalizedFullItemName
void GenerateLocalizedFullItemName(char (&out_pItemName)[128], const CLocalizationProvider* pLocalizationProvider,
                                   const IEconItemInterface* pEconItem); // client.dll:0x8e8260

// client.dll:0x8e9010 (404 B)
void CEconItemDescription::Generate_ItemName(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem) {
    VPROF_BUDGET("CEconItemDescription::Generate_ItemName()", "Econ Description");

    const char* pszCustomName = pEconItem->GetCustomName();
    if (pszCustomName && pszCustomName[0]) {
        char szName[128];
        if (pszCustomName[0] == '#' && pLocalizationProvider->Find(pszCustomName)) {
            _V_strncpy(szName, pLocalizationProvider->Find(pszCustomName), sizeof(szName));
        } else {
            _V_strncpy(szName, pszCustomName, sizeof(szName));
        }
        char szQuotedName[128];
        _V_strncpy(szQuotedName, "''", sizeof(szQuotedName));
        _V_strncat(szQuotedName, szName, sizeof(szQuotedName), -1);
        _V_strncat(szQuotedName, "''", sizeof(szQuotedName), -1);
        AddDescLine(szQuotedName, ATTRIB_COL_LEVEL, kDescLineFlag_Name | kDescLineFlag_UserGenerated, nullptr, g_unDefaultDescSortKey);
    } else {
        char szItemName[128];
        GenerateLocalizedFullItemName(szItemName, pLocalizationProvider, pEconItem);
        AddDescLine(szItemName, ATTRIB_COL_LEVEL, kDescLineFlag_Name, nullptr, g_unDefaultDescSortKey);
    }
}

// client.dll:0x8e6e50 (77 B)
const char* CEconItemDescription::FindAccountPersonaName(uint32_t unAccountID) const {
    for (int i = 0; i < m_vecPersonaNames.Count(); i++) {
        if (m_vecPersonaNames[i].unAccountID == unAccountID) {
            return m_vecPersonaNames[i].loc_sPersonaName.Get();
        }
    }
    return "Unknown User";
}

// client.dll:0x8ed220 (820 B)
void CEconItemDescription::Generate_StrangifyTarget(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem) {
    VPROF_BUDGET("CEconItemDescription::Generate_StrangifyTarget()", "Econ Description");

    static CSchemaAttributeDefHandle pAttrDef_StrangifierTarget("strangifier target");

    float flTargetDefIndex;
    if (pAttrDef_StrangifierTarget && FindAttribute_UnsafeBitwiseCast<uint32_t>(pEconItem, pAttrDef_StrangifierTarget, &flTargetDefIndex)) {
        const uint32_t unTargetDefIndex = static_cast<uint32_t>(flTargetDefIndex);
        const CEconItemDefinition* pTargetDef = GetItemSchema()->GetItemDefinition(unTargetDefIndex, false);

        char szTargetName[128];
        if (pTargetDef->GetItemBaseName()) {
            const char* pszLocalizedName = pLocalizationProvider->Find(pTargetDef->GetItemBaseName());
            _V_strncpy(szTargetName, pszLocalizedName && pszLocalizedName[0] ? pszLocalizedName : pTargetDef->GetItemBaseName(), sizeof(szTargetName));
        }

        AddDescLine(CConstructLocalizedString(pLocalizationProvider, pLocalizationProvider->Find("ItemDescStrangify"), static_cast<const char*>(szTargetName)),
                    ATTRIB_COL_NEUTRAL, kDescLineFlag_Desc, nullptr, g_unDefaultDescSortKey);
    }
}

