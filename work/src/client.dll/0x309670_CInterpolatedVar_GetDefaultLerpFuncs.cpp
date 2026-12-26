// src: RTTI CInterpolatedVar<QAngle>, client.dll slot 58 at 0xd97b60.
// src: guess - GetDefaultLerpFuncs returns the callback stored at 0x1185d88.
#include "source2/interpolated_var.h"
#include "source2/mathlib_types.h"

template CInterpolationLerpFuncs* CInterpolatedVar<QAngle>::GetDefaultLerpFuncs();
