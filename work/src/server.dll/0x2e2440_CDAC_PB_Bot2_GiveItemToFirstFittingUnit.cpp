// src: disasm; str "add_synergy_on_equip"; definition keys of DACItemDef / DACUnitDef; called twice by server.dll:0x2e2720
#include "source2/server_dac_gamerules_w20.h"

#include "source2/dac_definitions.h"
#include "source2/server_dac_pb_bot2.h"

enum EUnitKeyword : int;
struct CKV3MemberName {
    uint32_t m_nHash;
    const char* m_pszName;
    CKV3MemberName(uint32_t nHash, const char* pszName) : m_nHash(nHash), m_pszName(pszName) {}
};
struct KeyValues3 {
    const char* GetMemberStringPtr(const CKV3MemberName& name, const char* pszDefault) const; // src: server.dll:0xb5ea80
};
EUnitKeyword LookupUnitKeywordByName(const char* pszKeyword); // src: server.dll:0x230640

static int32_t GetValueForLevel(const CUtlVector<int32_t>& vecValues, int32_t nLevel) {
    int32_t nIndex = nLevel - 1;
    if (vecValues.Count() == 0)
        return 0;
    nIndex = (nIndex < vecValues.Count() - 1) ? nIndex : (vecValues.Count() - 1);
    if (nIndex < 0)
        return vecValues[0];
    return vecValues[nIndex];
}

// guess: names of the three tests
static bool HasActiveAbility(const DACUnitDef* pUnitDef) {
    return !pUnitDef->m_bAIPassiveAbility && GetValueForLevel(pUnitDef->m_vecMaxMana, 1) != 0;
}

static bool AddsKeywordUnitHas(const DACItemDef* pItemDef, const DACUnitDef* pUnitDef) {
    const char* pszKeyword = pItemDef->m_pKVData->GetMemberStringPtr(CKV3MemberName(0x744fa0adu, "add_synergy_on_equip"), nullptr);
    return pszKeyword && pUnitDef->m_vecKeywords.HasElement(LookupUnitKeywordByName(pszKeyword));
}

static void AssignItemToUnit(PlayerSlot_t slot, int nItemSlot, int nEntIndex) {
    if (CDACPlayerState* pPlayer = g_pDACGameRules->GetPlayerStateForModify(slot))
        pPlayer->AssignItemToUnit(nItemSlot, nEntIndex);
}

// server.dll:0x2e2440 (728 B)
bool CDAC_PB_Bot2::GiveItemToFirstFittingUnit(const CUtlVector<CDACUnitState*>& vecUnits, CUtlVector<CDACUnitState*>& vecEquipped,
                                              bool bMeleeItemsToMelee, int nItemSlot, const DACItemDef* pItemDef) {
    for (int i = 0; i < vecUnits.Count(); ++i) {
        CDACUnitState* pUnit = vecUnits[i];
        if (vecEquipped.Find(pUnit) != vecEquipped.InvalidIndex() || pUnit->m_bIsPlaceableItem)
            continue;
        const DACUnitDef* pUnitDef = pUnit->m_pUnitDef;
        if (pUnitDef->m_bDisableItems)
            continue;
        if (pItemDef->m_bMeleeOnly && pUnitDef->m_nAttackRange > 1)
            continue;
        if (pItemDef->m_bRangedOnly && pUnitDef->m_nAttackRange <= 1)
            continue;
        if (pItemDef->m_bRequiresAbility && pUnitDef->m_bAIPassiveAbility)
            continue;
        if (AddsKeywordUnitHas(pItemDef, pUnitDef))
            continue;
        if (bMeleeItemsToMelee && pItemDef->m_bAIIsMelee && !pUnitDef->m_bAIIsMelee)
            continue;
        if (HasActiveAbility(pUnitDef)) {
            if (pItemDef->m_bAIRequiresPassive)
                continue;
        } else if (pItemDef->m_bAIRequiresAbility) {
            continue;
        }

        AssignItemToUnit(PlayerSlot_t{ m_unPlayerSlot }, nItemSlot, pUnit->m_nEntIndex);
        vecEquipped.AddToTail(pUnit);
        return true;
    }
    return false;
}
