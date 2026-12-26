// src: str "World-space text" / "CPointWorldText" (server.dll:0x911910)
// VScript class description for CPointWorldText (BEGIN_SCRIPTDESC block with its script-bound methods; base CBaseModelEntity).
#include "../../include/source2/vscript/ivscript.h"
#include "source2/server_entity_world_leaves.h"

BEGIN_SCRIPTDESC(CPointWorldText, CBaseModelEntity, "World-space text")
    DEFINE_SCRIPTFUNC_PARAMS(SetMessage, "SetMessage", "Set the message on this entity.", "pMessage")
END_SCRIPTDESC()
