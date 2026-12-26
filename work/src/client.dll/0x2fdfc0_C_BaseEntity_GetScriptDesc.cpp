// src: str "Root class of all client-side entities" / "C_BaseEntity" (client.dll:0x2fdfc0)
// VScript class description for C_BaseEntity (1254 B chain); the base description comes from the entity
// library getter for CEntityInstance (client.dll:0xaf4d00, declared in vscript/ivscript.h).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/client_entities.h"

BEGIN_SCRIPTDESC(C_BaseEntity, CEntityInstance, "Root class of all client-side entities")
    DEFINE_SCRIPTFUNC(GetAbsOrigin, "")
    DEFINE_SCRIPTFUNC(GetTeamNumber, "")
    DEFINE_SCRIPTFUNC_PARAMS(Script_SetContextThink, "SetContextThink", "Set a think function on this entity.", "pszContextName\0hThinkFunc\0flInterval")
END_SCRIPTDESC()
