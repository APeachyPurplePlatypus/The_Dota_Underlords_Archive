// src: str "VR hand that controls poses and controller state" / "CPropVRHand" (server.dll:0x91da10)
// VScript class description for CPropVRHand (BEGIN_SCRIPTDESC block with its script-bound methods; base CBaseAnimating).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/server_prop_vr_hand.h"

BEGIN_SCRIPTDESC(CPropVRHand, CBaseAnimating, "VR hand that controls poses and controller state")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptFireHapticPulse, "FireHapticPulse", "Fire a haptic pulse on this hand. [0,2] for strength.", "nStrength")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptFireHapticPulsePrecise, "FireHapticPulsePrecise", "Fire a haptic pulse on this hand. Specify the duration in micro seconds.", "nPulseDuration")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptSetHandAttachment, "SetHandAttachment", "Set the attachment for this hand", "hAttachment")
    DEFINE_SCRIPTFUNC_NAMED(ScriptGetHandAttachment, "GetHandAttachment", "Get the attachment on this hand")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptAddHandAttachment, "AddHandAttachment", "Add the attachment to this hand", "hAttachment")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptRemoveHandAttachmentByHandle, "RemoveHandAttachmentByHandle", "Remove hand attachment by handle", "hAttachment")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptFindHandModelOverride, "FindHandModelOverride", "Find a specific model override for this hand", "pModelName")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptAddHandModelOverride, "AddHandModelOverride", "Add a model override for this hand", "pModelName")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptRemoveHandModelOverride, "RemoveHandModelOverride", "Remove a model override for this hand", "pModelName")
    DEFINE_SCRIPTFUNC_NAMED(ScriptRemoveAllHandModelOverrides, "RemoveAllHandModelOverrides", "Remove all model overrides for this hand")
    DEFINE_SCRIPTFUNC_NAMED(ScriptGetPlayerOwner, "GetPlayer", "Get the player for this hand")
    DEFINE_SCRIPTFUNC_NAMED(ScriptGetHandID, "GetHandID", "Get hand ID")
    DEFINE_SCRIPTFUNC_NAMED(ScriptGetLiteralHandType, "GetLiteralHandType", "Get literal type for this hand")
    DEFINE_SCRIPTFUNC_NAMED(ScriptGetVelocity, "GetVelocity", "Get the filtered controller velocity.")
END_SCRIPTDESC()
