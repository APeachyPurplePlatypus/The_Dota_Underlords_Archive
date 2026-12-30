// src: RTTI .?AVCEconTool_StrangePart@@, str "strange part new counter ID"
//      disasm server.dll:0x9c2330 / client.dll:0x91a710 (863 B x2, cross-DLL twins).
#include "source2/econ_item_def_attributes.h"
#include "source2/econ_item_tools.h"

// server.dll:0x9c2330 / client.dll:0x91a710 (863 B x2)
bool CEconTool_StrangePart::CanApplyTo(const IEconItemInterface* pTool, const IEconItemInterface* pToolSubject) const {
    if (pToolSubject->GetQuality() != AE_STRANGE) {
        return false;
    }

    static CSchemaAttributeDefHandle pAttrDef_NewCounterID("strange part new counter ID");
    uint32_t unNewCounterID;
    if (!FindAttribute(pTool, pAttrDef_NewCounterID, &unNewCounterID)) {
        return false;
    }

    for (int i = 0; i < 5; ++i) {
        uint32_t unExistingCounterID;
        if (FindAttribute(pToolSubject, g_KillEaterAttr[i].m_attrType, &unExistingCounterID) &&
            unExistingCounterID == unNewCounterID) {
            return false;
        }
    }

    bool bHasFreeSlot = false;
    for (int i = 0; i < 5; ++i) {
        if (!g_KillEaterAttr[i].m_bIsUserCustomizable) {
            continue;
        }
        if (!FindAttribute(pToolSubject, g_KillEaterAttr[i].m_attrType)) {
            bHasFreeSlot = true;
            break;
        }
    }
    if (!bHasFreeSlot) {
        return false;
    }

    const CEconItemDefinition* pItemDef = pToolSubject->GetItemDefinition();
    if (!pItemDef) {
        return false;
    }

    for (int i = 0; i < m_vecRequiredTags.Count(); ++i) {
        econ_tag_handle_t tag = m_vecRequiredTags[i];
        int idx = pItemDef->m_vecTags.Find(tag);
        if (!pItemDef->m_vecTags.IsValidIndex(idx)) {
            return false;
        }
    }

    int nRequiredHero = m_nRequiredHero;
    if (nRequiredHero != 0) {
        bool bFoundHero = false;
        uint32_t unNumHeroes = pItemDef->GetNumSupportedHeroes();
        for (uint32_t i = 0; i < unNumHeroes; ++i) {
            if (pItemDef->GetSupportedHero(i) == nRequiredHero) {
                bFoundHero = true;
                break;
            }
        }
        if (!bFoundHero) {
            return false;
        }
    }

    if (m_nRequiredSlot != 0) {
        if (pItemDef->GetEquipSlot() != m_nRequiredSlot) {
            return false;
        }
    }

    return true;
}
