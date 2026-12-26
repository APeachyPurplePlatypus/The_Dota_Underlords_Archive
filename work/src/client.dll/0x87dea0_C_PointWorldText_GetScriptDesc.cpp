// src: str "World-space text" / "C_PointWorldText" (client.dll:0x87dea0)
// VScript class description for C_PointWorldText (BEGIN_SCRIPTDESC block with its script-bound methods; base C_BaseModelEntity).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/client_point_world_text.h"

BEGIN_SCRIPTDESC(C_PointWorldText, C_BaseModelEntity, "World-space text")
    DEFINE_SCRIPTFUNC_PARAMS(SetMessage, "SetMessage", "Set the message on this entity.", "pMessage")
END_SCRIPTDESC()
