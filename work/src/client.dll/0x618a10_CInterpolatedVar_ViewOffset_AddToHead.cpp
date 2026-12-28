// src: RTTI CInterpolatedVarArrayBase<CNetworkViewOffsetVector, false, false, CGlobalInterpolationLerpFuncs<CNetworkViewOffsetVector>>;
//      client.dll:0x618a10 FillGap (821 B) and client.dll:0x618d50 AddToHead (597 B).
//      Bodies in work/include/source2/interpolated_var_entries.h; type in client_wrapped_interpolated_var.h.
// Canonical recipe: game + /volatileMetadata- (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include),
// matching work/src/client.dll/0x258870_CInterpolatedVar_AddToHead.cpp.

#include "source2/client_wrapped_interpolated_var.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/client_interpolated_var_owner_lerp.h"
#include "source2/interpolated_var_entries.h"

template int CInterpolatedVarArrayBase<CNetworkViewOffsetVector, false, false, CGlobalInterpolationLerpFuncs<CNetworkViewOffsetVector>>::FillGap(int, int, int);
template void CInterpolatedVarArrayBase<CNetworkViewOffsetVector, false, false, CGlobalInterpolationLerpFuncs<CNetworkViewOffsetVector>>::AddToHead(int, int, const CNetworkViewOffsetVector*, bool);
