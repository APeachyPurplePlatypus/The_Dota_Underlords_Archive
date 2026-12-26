// src: RTTI - CEconWearable, server.dll slot 281 (+0x8c8).
#include "source2/server_econ_wearable.h"

// src: guess - server.dll:0x7c3a40 handles the wearable on the combat character.
void Server_EquipWearable(CBaseCombatCharacter* pCharacter, CEconWearable* pWearable, bool bForce);

// src: guess - RemoveFrom forwards the wearable only when both entities are active.
void CEconWearable::RemoveFrom(CBaseEntity* pOwner, bool bForce)
{
    if (!pOwner)
        return;

    CBaseCombatCharacter* pCharacter = pOwner->MyCombatCharacterPointer();
    if (pCharacter && Server_WearableIsEntityActive(pCharacter) && Server_WearableIsEntityActive(this))
        Server_EquipWearable(pCharacter, this, bForce);
}
