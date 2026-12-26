// src: RTTI (.?AVCDAC_Ability_Kunkka_GhostShip@@, vtable server.dll:0xcfc4a0 slot 245 (+0x7a8) -> 0x128510);
//      str "CDAC_Item_BloodthornOld::OnSpellStart" (CDAC_Ability slot 245);
//      imp vstdlib.dll!RandomInt; schema CDAC_Ability::m_hCastTarget (+0x508), CBaseEntity::m_iTeamNum (+0x23f).
// Canonical recipe: game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "include/w185_dac_entity_lookup_read.h"

extern "C" __declspec(dllimport) int32_t RandomInt(int32_t iMinVal, int32_t iMaxVal); // src: imp vstdlib.dll!RandomInt

class CDAC_Ability_Kunkka_GhostShip : public CDAC_Ability {
public:
    void OnSpellStart() override;                        // slot 245 (+0x7a8): server.dll:0x128510 (411 B)
    void LaunchGhostShip(Vector vecStart, Vector vecEnd); // src: guess - launches Ghost Ship from vecStart toward vecEnd (server.dll:0x128d70)
};

// server.dll:0x128510 (411 B)
void CDAC_Ability_Kunkka_GhostShip::OnSpellStart()
{
    int nColumn = RandomInt(0, 7);
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    float flX = (float)(nColumn * 128 - 448);
    Vector vecStart;
    if (pCaster->m_iTeamNum == 2)
    {
        vecStart = Vector(flX * 0.85f, -576.0f, 0.0f);
    }
    else
    {
        vecStart = Vector(flX, 576.0f, 0.0f);
    }
    LaunchGhostShip(vecStart, ToDACNPC(EntityFromHandle(m_hCastTarget))->m_pGameSceneNode->GetAbsOrigin());
}
