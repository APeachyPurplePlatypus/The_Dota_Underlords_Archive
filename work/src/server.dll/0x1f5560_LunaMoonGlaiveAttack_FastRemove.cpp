// Removes one entry of the Moon Glaive's list of attacks, server.dll:0x1f5560 (217 B).
// src: called by CDAC_Ability_Luna_MoonGlaive slot 255 (server.dll:0xfca4a, 0xfcec2) with its vector at +0x540.
// Body of the public SDK CUtlVector::FastRemove with the index widened first; the member itself, compiled with this element type,
// differs in one operand order. guess: name.
// flags: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include "source2/server_dac_ability_projectile_classes.h"

void FastRemoveMoonGlaiveAttack(CUtlVector<LunaMoonGlaiveAttack_t>* pAttacks, int nIndex) {
    Destruct(&pAttacks->Element(nIndex));
    if (pAttacks->m_Size > 0) {
        if (nIndex != pAttacks->m_Size - 1) {
            size_t nTarget = nIndex;
            memcpy(&pAttacks->Base()[nTarget], &pAttacks->Base()[pAttacks->m_Size - 1], sizeof(LunaMoonGlaiveAttack_t));
        }
        --pAttacks->m_Size;
    }
}
