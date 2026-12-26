// src: RTTI CInterpolatedVar<CNetworkViewOffsetVector>, client.dll slot 54 at 0xe1d3c0.
// src: guess - GetLerpFuncs returns the callback stored at 0x118c328.
#include "source2/interpolated_var.h"

// src: RTTI VCNetworkViewOffsetVector@@, defined in client_wrapped_interpolated_var.h.
class CNetworkViewOffsetVector;

template CInterpolationLerpFuncs* CInterpolatedVar<CNetworkViewOffsetVector>::GetLerpFuncs();
