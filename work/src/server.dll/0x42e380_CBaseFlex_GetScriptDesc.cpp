// src: str "Animated characters who have vertex flex capability." / "CBaseFlex" (server.dll:0x42e380)
// VScript class description for CBaseFlex (BEGIN_SCRIPTDESC block with its script-bound methods).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/server_entities.h"

BEGIN_SCRIPTDESC(CBaseFlex, CBaseAnimating, "Animated characters who have vertex flex capability.")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptPlayScene, "ScriptPlayScene", "( vcd file, delay ) - play specified vcd file", "pszScene\0flDelay")
    DEFINE_SCRIPTFUNC_NAMED(ScriptGetOldestScene, "GetCurrentScene", "Returns the instance of the oldest active scene entity (if any).")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptGetSceneByIndex, "GetSceneByIndex", "Returns the instance of the scene entity at the specified index.", "index")
END_SCRIPTDESC()
