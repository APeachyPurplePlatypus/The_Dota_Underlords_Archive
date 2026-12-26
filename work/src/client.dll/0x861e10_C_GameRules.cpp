// src: RTTI (.?AVC_GameRules@@ in client.dll:0x861ed0, 0x861f70)
// Reconstructed C_GameRules::GetAmmoDamage and GetSaveComment.

#include "../../include/source2/client_game_rules.h"

float C_GameRules::GetAmmoDamage(IGameRulesEntity* pAttacker, IGameRulesEntity* pVictim, int32_t nAmmoType) {
    (void)pVictim;
    int32_t nDmg;
    if (pAttacker->IsPlayer()) {
        nDmg = AmmoDef_PlrDamage(nAmmoType);
    } else {
        nDmg = AmmoDef_NpcDamage(nAmmoType);
    }
    return static_cast<float>(nDmg);
}

CUtlString C_GameRules::GetSaveComment() {
    CUtlString sComment;
    sComment.Set("SOURCE2 SAVE COMMENT");
    return sComment;
}
