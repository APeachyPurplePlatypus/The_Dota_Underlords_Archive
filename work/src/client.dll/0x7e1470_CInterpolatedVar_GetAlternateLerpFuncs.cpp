// src: RTTI CInterpolatedVar<Vector>, client.dll slot 55 at 0xe60760.
// src: guess - GetUpdateFuncs returns the callback stored at 0x119bee0.
#include "source2/interpolated_var.h"
#include "source2/mathlib_types.h"

template CInterpolationUpdateFuncs* CInterpolatedVar<Vector>::GetUpdateFuncs();
