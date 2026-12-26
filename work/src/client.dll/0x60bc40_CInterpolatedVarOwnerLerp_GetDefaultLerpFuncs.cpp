// src: RTTI CInterpolatedVarProceduralUsingOwnerLerp<AnimationOperationHistory_t, C_BaseAnimatingController>.
// src: guess - slot 58 returns the default interpolation callback at client.dll 0x118c348.
#include "source2/client_interpolated_var_owner_lerp.h"

class AnimationOperationHistory_t;
class C_BaseAnimatingController;

template InterpOwnerHook_t<AnimationOperationHistory_t>*
CInterpolatedVarProceduralUsingOwnerLerp<AnimationOperationHistory_t, C_BaseAnimatingController>::GetDefaultLerpFuncs();
