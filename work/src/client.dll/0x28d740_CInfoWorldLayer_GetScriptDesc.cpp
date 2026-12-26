// src: str "a world layer in a dota map" / "CInfoWorldLayer" (client.dll:0x28d740)
// VScript class description for the client CInfoWorldLayer; base description getter client.dll:0x2fdfc0
// (str "Root class of all client-side entities" / "C_BaseEntity").
#define CLIENT_DLL
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/info_world_layer.h"

class C_BaseEntity;

BEGIN_SCRIPTDESC(CInfoWorldLayer, C_BaseEntity, "a world layer in a dota map")
    DEFINE_SCRIPTFUNC_NAMED(Script_ShowWorldLayer, "ShowWorldLayer", "Shows this layer")
    DEFINE_SCRIPTFUNC_NAMED(Script_HideWorldLayer, "HideWorldLayer", "Hides this layer")
END_SCRIPTDESC()
