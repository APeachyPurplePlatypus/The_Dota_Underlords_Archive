// src: RTTI CInterpolatedVar<CNetworkViewOffsetVector>, client.dll slot 58 at 0xe1d3e0.
// src: guess - GetDefaultLerpFuncs returns the callback stored at 0x118c310.
#include "source2/interpolated_var.h"

struct CNetworkViewOffsetVector; // Defined in source2/client_wrapped_interpolated_var.h.

template CInterpolationLerpFuncs* CInterpolatedVar<CNetworkViewOffsetVector>::GetDefaultLerpFuncs();
