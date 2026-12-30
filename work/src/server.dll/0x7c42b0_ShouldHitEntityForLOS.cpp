// src: disasm (server.dll:0x7c42b0, callback registered at 0x92d288)
// src: public Source SDK const.h (EFL_DONTBLOCKLOS), guess: callback name and mask argument
#include "source2/server_entities.h"

bool ShouldHitEntityForLOS(CBaseEntity* pEntity, uint64_t)
{
    return !pEntity->MyCombatCharacterPointer() && !pEntity->EntSlot158() &&
           pEntity->BlocksLOS();
}
