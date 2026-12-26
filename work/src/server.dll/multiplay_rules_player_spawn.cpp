#include "source2/server_entities.h"

// src: guess - CMultiplayRules slot 76 equips the spawning player via game_player_equip.
void CMultiplayRules::PlayerSpawn(CBasePlayer* pPlayer)
{
    CBaseEntity* pEquip = nullptr;
    pPlayer->EquipSuit(true);

    do
    {
        CEntityByClassnameIterator iter(pEquip, "game_player_equip", 0, 0);
        pEquip = iter.Next();
        if (pEquip)
            pEquip->Touch(pPlayer);
    } while (pEquip);
}
