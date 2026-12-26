// src: str "Base entity with model" / "C_BaseModelEntity" (client.dll:0x2fb400)
// VScript class description for C_BaseModelEntity (BEGIN_SCRIPTDESC block with its script-bound methods; base C_BaseEntity).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/client_entities.h"

BEGIN_SCRIPTDESC(C_BaseModelEntity, C_BaseEntity, "Base entity with model")
    DEFINE_SCRIPTFUNC_NAMED(ScriptGetRenderAlpha, "GetRenderAlpha", "GetRenderAlpha(): Get the alpha modulation of this entity.")
END_SCRIPTDESC()
