// src: RTTI CInterpolatedVar<Vector>, client.dll slot 54 at 0xe60758.
// src: guess - GetLerpFuncs returns the callback stored at 0x119bef8.
#include "source2/interpolated_var.h"
#include "source2/mathlib_types.h"

template CInterpolationLerpFuncs* CInterpolatedVar<Vector>::GetLerpFuncs();
