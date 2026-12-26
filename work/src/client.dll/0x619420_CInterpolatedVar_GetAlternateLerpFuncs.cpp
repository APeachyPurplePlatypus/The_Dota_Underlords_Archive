// src: RTTI CInterpolatedVar<CNetworkViewOffsetVector>, client.dll slot 55 at 0xe1d3c8.
// src: guess - GetUpdateFuncs returns the callback stored at 0x118c780.
#include "source2/interpolated_var.h"

// src: RTTI VCNetworkViewOffsetVector@@, defined in client_wrapped_interpolated_var.h.
class CNetworkViewOffsetVector;

template CInterpolationUpdateFuncs* CInterpolatedVar<CNetworkViewOffsetVector>::GetUpdateFuncs();
