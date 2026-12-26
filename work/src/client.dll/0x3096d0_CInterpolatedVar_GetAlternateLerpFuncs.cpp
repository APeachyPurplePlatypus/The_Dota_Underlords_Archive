// src: RTTI CInterpolatedVar<QAngle>, client.dll slot 55 at 0xd97b48.
// src: guess - GetUpdateFuncs returns the callback stored at 0x1185da0.
#include "source2/interpolated_var.h"
#include "source2/mathlib_types.h"

template CInterpolationUpdateFuncs* CInterpolatedVar<QAngle>::GetUpdateFuncs();
