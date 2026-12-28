// A new value of an interpolated variable goes into its history; the answer is whether it differs from the newest entries.
// src: RTTI CInterpolatedVarArrayBase; public Source SDK interpolatedvar.h (NoteChanged). Bodies: interpolated_var_entries.h
// A /GL link: the shipped callers leave a place for the last argument of AddToHead in their frame, but do not store it.
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/mathlib/vector.h"
#include "source2/client_interpolated_var_owner_lerp.h"
#include "source2/interpolated_var_entries.h"
#include "source2/interpolated_var_value_types.h"

template bool CInterpolatedVarArrayBase<EnableRenderingInfo_t, false, true, CGlobalInterpolationLerpFuncs<EnableRenderingInfo_t>>::InternalReset(int, EnableRenderingInfo_t*, int); // client.dll:0x258dc0
template bool CInterpolatedVarArrayBase<MeshGroupMaskInfo_t, false, true, CGlobalInterpolationLerpFuncs<MeshGroupMaskInfo_t>>::InternalReset(int, MeshGroupMaskInfo_t*, int); // client.dll:0x79df60
template bool CInterpolatedVarArrayBase<CHistoryId, false, true, COwnerInterpolationLerpFuncs<CHistoryId, CAnimGraphHistoryInterpolationHook>>::InternalReset(int, CHistoryId*, int); // client.dll:0x2d5910
template bool CInterpolatedVarArrayBase<float, false, true, CGlobalInterpolationLerpFuncs<float>>::InternalReset(int, float*, int); // client.dll:0x60e5a0
