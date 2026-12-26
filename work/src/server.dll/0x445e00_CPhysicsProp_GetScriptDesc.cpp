// src: str "Physics props" / "CPhysicsProp" (server.dll:0x445e00)
// VScript class description for CPhysicsProp (BEGIN_SCRIPTDESC block with its script-bound methods).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/server_entities.h"

BEGIN_SCRIPTDESC(CPhysicsProp, CBaseAnimating, "Physics props")
    DEFINE_SCRIPTFUNC(EnableMotion, "Enable motion for the prop")
    DEFINE_SCRIPTFUNC_NAMED(ScriptDisableMotion, "DisableMotion", "Disable motion for the prop")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptSetDynamicVsDynamicContinuous, "SetDynamicVsDynamicContinuous", "Enable/disable dynamic vs dynamic continuous collision traces", "bIsDynamicVsDynamicContinuousEnabled")
END_SCRIPTDESC()
