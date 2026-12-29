// src: RTTI CInterpolatedVarArrayBase<CNetworkViewOffsetVector, false, false, CGlobalInterpolationLerpFuncs<CNetworkViewOffsetVector>>;
//      public Source SDK interpolatedvar.h (RestoreToLastNetworked); client.dll:0x616970 (255 B, 6 chunks).
//      Body in work/include/source2/interpolated_var_entries.h; type in client_wrapped_interpolated_var.h.
// Canonical recipe: game + /volatileMetadata- (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include).

#include "source2/client_wrapped_interpolated_var.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/client_interpolated_var_owner_lerp.h"
#include "source2/interpolated_var_entries.h"

template void CInterpolatedVarArrayBase<CNetworkViewOffsetVector, false, false, CGlobalInterpolationLerpFuncs<CNetworkViewOffsetVector>>::RestoreToLastNetworked(int);
