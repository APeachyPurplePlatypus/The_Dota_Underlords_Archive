// src: RTTI CInterpolatedVar<Vector>, client.dll slot 58 at 0xe60778.
// src: guess - GetDefaultLerpFuncs returns the callback stored at 0x119bec8.
#include "source2/interpolated_var.h"
#include "source2/mathlib_types.h"

template CInterpolationLerpFuncs* CInterpolatedVar<Vector>::GetDefaultLerpFuncs();
