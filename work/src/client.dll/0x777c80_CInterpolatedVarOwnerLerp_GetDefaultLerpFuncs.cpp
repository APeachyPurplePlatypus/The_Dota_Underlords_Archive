// src: RTTI CInterpolatedVarProceduralUsingOwnerLerp<CIKInterpolationState, CSkeletonInstance>.
// src: guess - slot 58 returns the default IK interpolation callback at client.dll 0x119b660.
#include "source2/client_interpolated_var_ops.h"
#include "source2/client_interpolated_var_owner_lerp.h"

template InterpOwnerHook_t<CIKInterpolationState>*
CInterpolatedVarProceduralUsingOwnerLerp<CIKInterpolationState, CSkeletonInstance>::GetDefaultLerpFuncs();
