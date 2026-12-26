// src: RTTI CInterpolatedVarProceduralUsingOwnerLerp<CClothSnapshotState, CModelState>.
// src: guess - returns the default cloth interpolation callback at client.dll 0x119b648.
#include "source2/client_interpolated_var_ops.h"
#include "source2/client_interpolated_var_owner_lerp.h"

template InterpOwnerHook_t<CClothSnapshotState>*
CInterpolatedVarProceduralUsingOwnerLerp<CClothSnapshotState, CModelState>::GetDefaultLerpFuncs();
