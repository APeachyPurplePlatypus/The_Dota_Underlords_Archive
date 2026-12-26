// src: str "HMD Avatar that owns the VR hands" / "CPropHMDAvatar" (server.dll:0x916fb0)
// VScript class description for CPropHMDAvatar (BEGIN_SCRIPTDESC block with its script-bound methods; base CBaseAnimating).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/server_prop_hmd_avatar.h"

BEGIN_SCRIPTDESC(CPropHMDAvatar, CBaseAnimating, "HMD Avatar that owns the VR hands")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptGetVRHand, "GetVRHand", "Get VR hand by ID", "nHandID")
END_SCRIPTDESC()
