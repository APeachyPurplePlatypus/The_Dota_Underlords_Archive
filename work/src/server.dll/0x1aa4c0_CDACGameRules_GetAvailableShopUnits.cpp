// src: disasm (server.dll:0x1aa4c0..0x1aa625, 357 B, 3 CHAININFO chunks);
//      guess - CDACGameRules::GetAvailableShopUnits, DACShopUnitOffer_t (collects non-null shop offers with slot index).

#include <stdint.h>

#include "source2/server_dac_gamerules_w20.h"

struct DACShopUnitOffer_t {
    int32_t m_nShopIndex;
    const DACUnitDef* m_pUnitDef;
};

class CDACGameRulesShopOffers : public CDACGameRules {
public:
    CUtlVector<DACShopUnitOffer_t> GetAvailableShopUnits(PlayerSlot_t slot);
};

CUtlVector<DACShopUnitOffer_t> CDACGameRulesShopOffers::GetAvailableShopUnits(PlayerSlot_t slot)
{
    CDACPlayerState* pPlayer = GetPlayerState(slot);
    CUtlVector<DACShopUnitOffer_t> vecResult;
    for (int i = 0; i < pPlayer->m_vecShopUnits.Count(); ++i) {
        const DACUnitDef* pUnitDef = pPlayer->m_vecShopUnits[i].m_pUnitDef;
        if (pUnitDef) {
            DACShopUnitOffer_t offer;
            offer.m_nShopIndex = i;
            offer.m_pUnitDef = pUnitDef;
            vecResult.AddToTail(offer);
        }
    }
    return vecResult;
}
