// src: str "Base Trigger for all the triggers" / "CBaseTrigger" (server.dll:0x449460)
// VScript class description for CBaseTrigger (BEGIN_SCRIPTDESC block with its script-bound methods).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/server_trigger.h"

BEGIN_SCRIPTDESC(CBaseTrigger, CBaseEntity, "Base Trigger for all the triggers")
    DEFINE_SCRIPTFUNC_PARAMS(Script_IsTouching, "IsTouching", "Checks whether the passed entity is touching the trigger.", "hEnt")
    DEFINE_SCRIPTFUNC_NAMED(ScriptEnable, "Enable", "Enable the trigger")
    DEFINE_SCRIPTFUNC_NAMED(ScriptDisable, "Disable", "Disable's the trigger")
END_SCRIPTDESC()
