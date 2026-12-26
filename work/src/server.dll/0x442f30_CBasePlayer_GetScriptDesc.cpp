// src: str "The player entity." / "CBasePlayer" (server.dll:0x442f30)
// VScript class description for CBasePlayer (BEGIN_SCRIPTDESC block with its script-bound methods).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/server_entities.h"

BEGIN_SCRIPTDESC(CBasePlayer, CBaseCombatCharacter, "The player entity.")
    DEFINE_SCRIPTFUNC_NAMED(ScriptGetHMDAvatar, "GetHMDAvatar", "Returns the HMD Avatar entity for this player if it exists.")
    DEFINE_SCRIPTFUNC_NAMED(ScriptGetHMDAnchor, "GetHMDAnchor", "Returns the HMD anchor entity for this player if it exists.")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptIsVRControllerButtonPressed, "IsVRControllerButtonPressed", "Returns true if the controller button is pressed.", "nButton")
    DEFINE_SCRIPTFUNC_NAMED(ScriptIsVRDashboardShowing, "IsVRDashboardShowing", "Returns true if the SteamVR dashboard is showing for this player.")
    DEFINE_SCRIPTFUNC(GetVRControllerType, "Returns the type of controller being used while in VR.")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptGetPlayArea, "GetPlayArea", "Returns the Vector position of the point you ask for. Pass 0-3 to get the four points.", "nPoint")
    DEFINE_SCRIPTFUNC_NAMED(ScriptAreChaperoneBoundsVisible, "AreChaperoneBoundsVisible", "Returns whether this player's chaperone bounds are visible.")
    DEFINE_SCRIPTFUNC_NAMED(ScriptIsUsePressed, "IsUsePressed", "Returns true if the use key is pressed.")
    DEFINE_SCRIPTFUNC_NAMED(ScriptGetUserID, "GetUserID", "Returns the player's user id.")
    DEFINE_SCRIPTFUNC_NAMED(ScriptIsPlayerNoclipping, "IsNoclipping", "Returns true if the player is in noclip mode.")
END_SCRIPTDESC()
