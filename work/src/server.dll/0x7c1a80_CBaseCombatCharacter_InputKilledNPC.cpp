// src: str "InputKilledNPC" / "KilledNPC" (CBaseCombatCharacter data description names this body); Source SDK
//      game/server/basecombatcharacter.cpp CBaseCombatCharacter::InputKilledNPC:
//      `OnKilledNPC( inputdata.pActivator ? inputdata.pActivator->MyCombatCharacterPointer() : NULL );`
#include "../../include/source2/server_entities.h"

// server.dll:0x7c1a80 (67 B)
void CBaseCombatCharacter::InputKilledNPC(inputdata_t& inputdata)
{
    CBaseEntity* pActivator = static_cast<CBaseEntity*>(inputdata.pActivator);
    OnKilledNPC(pActivator ? pActivator->MyCombatCharacterPointer() : nullptr);
}
