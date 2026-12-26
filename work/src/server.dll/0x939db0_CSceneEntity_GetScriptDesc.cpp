// src: str "Choreographed scene which controls animation and/or dialog on one or more actors." / "CSceneEntity" (server.dll:0x939db0)
// VScript class description for CSceneEntity (BEGIN_SCRIPTDESC block with its script-bound methods).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/server_entities.h"

BEGIN_SCRIPTDESC(CSceneEntity, CBaseEntity, "Choreographed scene which controls animation and/or dialog on one or more actors.")
    DEFINE_SCRIPTFUNC(EstimateLength, "Returns length of this scene in seconds.")
    DEFINE_SCRIPTFUNC(IsPlayingBack, "If this scene is currently playing.")
    DEFINE_SCRIPTFUNC(IsPaused, "If this scene is currently paused.")
    DEFINE_SCRIPTFUNC_NAMED(ScriptStartPlayback, "Start", "Start scene playback, takes activatorEntity as param")
    DEFINE_SCRIPTFUNC_NAMED(ScriptCancelPlayback, "Cancel", "Cancel scene playback")
    DEFINE_SCRIPTFUNC(AddBroadcastTeamTarget, "Adds a team (by index) to the broadcast list")
    DEFINE_SCRIPTFUNC(RemoveBroadcastTeamTarget, "Removes a team (by index) from the broadcast list")
    DEFINE_SCRIPTFUNC_NAMED(ScriptFindNamedEntity, "FindNamedEntity", "given an entity reference, such as !target, get actual entity from scene object")
    DEFINE_SCRIPTFUNC_NAMED(ScriptLoadSceneFromString, "LoadSceneFromString", "given a dummy scene name and a vcd string, load the scene")
    DEFINE_SCRIPTFUNC_NAMED(ScriptFindCamera, "FindCamera", "Get the camera")
END_SCRIPTDESC()
