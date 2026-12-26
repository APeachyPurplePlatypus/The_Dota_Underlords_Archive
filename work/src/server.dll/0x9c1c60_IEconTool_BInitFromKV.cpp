// src: RTTI IEconTool (vtable server.dll:0xf98a18 slot 1); str "type", "use_string", "restriction",
//      "usage_capabilities", "usage", "bonus_itemdefs"; public TF2 econ_item_tools.cpp (IEconTool constructor body,
//      StringFieldToInt over g_Capabilities).
// IEconTool::BInitFromKV  server.dll:0x9c1c60 / client.dll:0x91a040 (918 B, 7 chunks)
// IEconTool::InitBonusItemDefs  server.dll:0x9c2000 / client.dll:0x91a3e0 (332 B, 5 chunks; guess: name)
// Recipe: game area, 14.29 (30133) valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/include/source2
//         /Iwork/src/server.dll/include
// Note: the capability loop computes the bits into a local that is never stored (the shipped code calls GetInt for
//       every known capability key and drops the result), mirrored here as written in the item definition reader.
#include "source2/econ_item_tools.h"
#include "i13_econ_keyvalues.h"

extern "C" __declspec(dllimport) int V_atoi(const char* str); // src: imp:tier0.dll!V_atoi

bool IEconTool::BInitFromKV(KeyValues* pKVDef, CUtlVector<CUtlString>* pVecErrors) {
    if (!m_bInitFromKV)
        return true;

    static CKeyValuesSymbol s_symType("type");
    m_pszTypeName = g_pEconSymbolTable->AddString(pKVDef->GetString(s_symType, nullptr));
    static CKeyValuesSymbol s_symUseString("use_string");
    m_pszUseString = g_pEconSymbolTable->AddString(pKVDef->GetString(s_symUseString, nullptr));
    static CKeyValuesSymbol s_symRestriction("restriction");
    m_pszUsageRestriction = g_pEconSymbolTable->AddString(pKVDef->GetString(s_symRestriction, nullptr));

    item_capabilities_t unCapabilities = ITEM_CAP_NONE;
    static CKeyValuesSymbol s_symUsageCapabilities("usage_capabilities");
    KeyValues* pCapabilitiesKV = pKVDef->FindKey(s_symUsageCapabilities);
    if (pCapabilitiesKV) {
        FOR_EACH_SUBKEY(pCapabilitiesKV, pCapabilityKV) {
            int nCapability = StringFieldToInt(pCapabilityKV->GetName(), g_Capabilities, 29);
            if (nCapability >= 0) {
                if (pCapabilityKV->GetBool())
                    unCapabilities |= (1 << nCapability);
                else
                    unCapabilities &= ~(1 << nCapability);
            }
        }
    }

    static CKeyValuesSymbol s_symUsage("usage");
    KeyValues* pUsageKV = pKVDef->FindKey(s_symUsage);
    if (pUsageKV)
        InitBonusItemDefs(pUsageKV);
    return true;
}

void IEconTool::InitBonusItemDefs(KeyValues* pUsageKV) {
    if (pUsageKV) {
        KeyValues* pBonusItemDefs = pUsageKV->FindKey("bonus_itemdefs");
        if (pBonusItemDefs) {
            FOR_EACH_SUBKEY(pBonusItemDefs, pBonusItemDef) {
                m_vecBonusItemDef.AddToTail(item_definition_index_t(V_atoi(pBonusItemDef->GetName())));
            }
        }
    }
}
