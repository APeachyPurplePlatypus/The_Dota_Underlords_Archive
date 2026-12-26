// src: str "Dynamic, shadow casting light source." / "CEnvProjectedTexture" (server.dll:0x439780)
// VScript class description for CEnvProjectedTexture (BEGIN_SCRIPTDESC block with its script-bound methods).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/server_env_projected_texture.h"

BEGIN_SCRIPTDESC(CEnvProjectedTexture, CBaseEntity, "Dynamic, shadow casting light source.")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptSetLinearAttenuation, "SetLinearAttenuation", "Set light linear attenuation value", "flAtten")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptSetQuadraticAttenuation, "SetQuadraticAttenuation", "Set light quadratic attenuation value", "flAtten")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptSetNearZ, "SetNearRange", "Set light minimum range", "flRange")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptSetFarZ, "SetFarRange", "Set light maximum range", "flRange")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptSetVolumetrics, "SetVolumetrics", "Turn on/off light volumetrics: bool bOn, float flIntensity, float flNoise, int nPlanes, float flPlaneOffset", "bOn\0flIntensity\0flNoise\0nPlanes\0flPlaneOffset")
END_SCRIPTDESC()
