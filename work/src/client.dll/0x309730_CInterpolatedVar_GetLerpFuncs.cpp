// src: RTTI CInterpolatedVar<QAngle>, client.dll slot 54 at 0xd97b40.
// src: guess - GetLerpFuncs returns the callback stored at 0x1185d78.
#include "source2/interpolated_var.h"
#include "source2/mathlib_types.h"

template CInterpolationLerpFuncs* CInterpolatedVar<QAngle>::GetLerpFuncs();
