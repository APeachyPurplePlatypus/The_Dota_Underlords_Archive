// src: RTTI CInterpolatedVarProceduralUsingOwnerLerp<AnimationOperationHistory_t, C_BaseAnimatingOverlayController>.
// src: guess - slot 58 returns the default owner callback at client.dll 0x1184178.
#include "source2/client_interpolated_var_owner_lerp.h"

class AnimationOperationHistory_t;
class C_BaseAnimatingOverlayController;

template InterpOwnerHook_t<AnimationOperationHistory_t>*
CInterpolatedVarProceduralUsingOwnerLerp<AnimationOperationHistory_t, C_BaseAnimatingOverlayController>::GetDefaultLerpFuncs();
