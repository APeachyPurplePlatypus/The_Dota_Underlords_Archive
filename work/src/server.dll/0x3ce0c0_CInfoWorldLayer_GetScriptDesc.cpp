// src: str "a world layer in a dota map" / "CInfoWorldLayer" (server.dll:0x3ce0c0)
// VScript class description for the server CInfoWorldLayer; base description getter server.dll:0x427f00
// (str "Root class of all server-side entities" / "CBaseEntity").
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/info_world_layer.h"

class CBaseEntity;

BEGIN_SCRIPTDESC(CInfoWorldLayer, CBaseEntity, "a world layer in a dota map")
    DEFINE_SCRIPTFUNC_NAMED(Script_ShowWorldLayer, "ShowWorldLayer", "Shows this layer")
    DEFINE_SCRIPTFUNC_NAMED(Script_HideWorldLayer, "HideWorldLayer", "Hides this layer")
END_SCRIPTDESC()
