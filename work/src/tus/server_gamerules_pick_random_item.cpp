// src: disasm; called for the item choices of a player (server.dll:0x32cd29, 0x32cf21).
// Link-time build: the shipped callers never pass the last parameter. The object build keeps the vector's allocation count in an own
// stack slot; the shipped code and the link keep it in the home slot of that parameter. No other function is in the group.
#include "source2/server_dac_gamerules_w20.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"

extern "C" __declspec(dllimport) int RandomInt(int nMin, int nMax); // src: imp:vstdlib.dll!RandomInt

enum EDACItemType { // names: strings "EDACItemType_%s"; values: loader host.dll:0x1b6c41
    EDACItemType_Global = 0,
    EDACItemType_Equipment_Offensive = 1,
    EDACItemType_Equipment_Defensive = 2,
    EDACItemType_Equipment_Support = 3,
    EDACItemType_Equipment_Hat = 9,
};

inline bool IsEquipment(const DACItemDef* pItemDef)
{
    return pItemDef->m_eType == EDACItemType_Equipment_Offensive || pItemDef->m_eType == EDACItemType_Equipment_Defensive ||
           pItemDef->m_eType == EDACItemType_Equipment_Support || pItemDef->m_eType == EDACItemType_Equipment_Hat;
}

// server.dll:0x1cb440 (1008 B)
const DACItemDef* CDACGameRules::PickRandomItem(int32_t nTier, const CUtlVector<const DACItemDef*>& vecExcluded,
                                                const CUtlVector<const DACItemDef*>& vecOffered, bool bEquipmentOnly, int32_t nUnused)
{
    CUtlVector<const DACItemDef*> vecCandidates;
    const auto& vecItems = *static_cast<const CUtlVector<const DACItemDef*>*>(g_pDACGameManager->GetItemDefinitions());
    for (const DACItemDef* pItemDef : vecItems) {
        if (pItemDef->m_nTier != nTier)
            continue;
        if (vecExcluded.Find(pItemDef) >= 0)
            continue;
        if (bEquipmentOnly && !IsEquipment(pItemDef))
            continue;

        vecCandidates.AddToTail(pItemDef);
        if (vecOffered.Find(pItemDef) >= 0 && pItemDef->m_eType == EDACItemType_Global)
            continue;
        vecCandidates.AddToTail(pItemDef);
        vecCandidates.AddToTail(pItemDef);
    }

    if (vecCandidates.Count() != 0)
        return vecCandidates[RandomInt(0, vecCandidates.Count() - 1)];
    if (nTier <= 1)
        return nullptr;
    return PickRandomItem(nTier - 1, vecExcluded, vecOffered, bEquipmentOnly, -1);
}
