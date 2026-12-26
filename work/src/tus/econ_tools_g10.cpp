// src: RTTI (.?AVCEconTool_SocketChisel@@, .?AVCEconTool_SupplyCrate@@, .?AVCEconStyleInfo@@,
//            .?AV?$TSocketIterator@VCItemSocket_AssetModifier@@@@, .?AVCSchemaAttributeType_Default@@,
//            .?AV?$CAttributeIterator_GetTypedAttributeValue@VCAttribute_String@@V1@@@);
//      str `"items_per_treasure"`, `"no_dupe_loot_list_override"`;
//      server.dll:0x9c0360/0x99ce40/0x297470/0x9c8b70/0x9a4080/0x296950,
//      client.dll:0x918910/0x8de6d0/0x666170/0x91ea30/0x8fc6f0/0x6b4c90.
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/econ_tools_g10.h"

bool CEconTool_SocketChisel::CanApplyTo(void* pTool, IChiselTargetItem* pItem) { // src: server.dll:0x9c0360, client.dll:0x918910 (31 B x2, exact-refs)
    (void)pTool;
    return pItem->HasSocket(1) != 0;
}

bool CEconTool_SupplyCrate::BInitFromKV(SupplyCrateKV* pKV, int32_t* pVecErrors) { // src: server.dll:0x99ce40, client.dll:0x8de6d0 (194 B x2)
    m_nItemsPerTreasure = 0;
    if (!IEconTool_SupplyCrate_BaseInit(this, pKV, pVecErrors)) {
        return false;
    }
    m_nItemsPerTreasure = static_cast<uint8_t>(pKV->GetInt("items_per_treasure", 1));
    const char* pszOverride = pKV->GetString("no_dupe_loot_list_override", nullptr, nullptr, nullptr);
    int nLen = pszOverride ? static_cast<int>(strlen(pszOverride)) : 0;
    SupplyCrateSymbol sym;
    g_pSupplyCrateSymTable->AddString(&sym, pszOverride, nLen);
    m_sNoDupeLootOverride = sym.m_Val;
    return (!pVecErrors || *pVecErrors == 0);
}

CEconStyleInfo::~CEconStyleInfo() { // src: server.dll:0x297470, client.dll:0x666170 (226 B x2)
    if (m_pSub78) {
        delete m_pSub78;
    }
    m_pSub78 = nullptr;
    if (m_pVec70) {
        delete m_pVec70;
    }
    m_pVec70 = nullptr;
}

bool CSchemaAttributeType_Default::BConvertStringToEconAttributeValue( // src: server.dll:0x9a4080, client.dll:0x8fc6f0 (82 B x2, exact-refs)
    const SchemaAttrDefInfo* pDef, const char* pszStr, SchemaAttrValue32* pOut, bool bForceFloat) const {
    if (bForceFloat) {
        pOut->flVal = pszStr ? V_atofloat32(pszStr) : 0.0f;
        return true;
    }
    if (pDef->m_bStoredAsInteger) {
        pOut->unVal = static_cast<uint32_t>(V_atoui64(pszStr));
        return true;
    }
    pOut->flVal = V_atofloat32(pszStr);
    return true;
}

template class TSocketIterator<CItemSocket_AssetModifier>;
template class CAttributeIterator_GetTypedAttributeValue<CAttribute_String, CAttribute_String>;
