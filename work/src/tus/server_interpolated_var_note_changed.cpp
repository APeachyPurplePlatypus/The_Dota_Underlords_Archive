// A new value of an interpolated variable goes into its history; the answer is whether it differs from the newest entries.
// src: RTTI CInterpolatedVarArrayBase; public Source SDK interpolatedvar.h (NoteChanged). Bodies: interpolated_var_entries.h
// A /GL link: the shipped callers leave a place for the last argument of AddToHead in their frame, but do not store it.
#include "source2/interpolated_var_entries.h"
#include "source2/interpolated_var_value_types.h"

template bool CInterpolatedVarArrayBase<EnableRenderingInfo_t, false, true, CGlobalInterpolationLerpFuncs<EnableRenderingInfo_t>>::InternalReset(int, EnableRenderingInfo_t*, int); // server.dll:0x0b3540
template bool CInterpolatedVarArrayBase<MeshGroupMaskInfo_t, false, true, CGlobalInterpolationLerpFuncs<MeshGroupMaskInfo_t>>::InternalReset(int, MeshGroupMaskInfo_t*, int); // server.dll:0x7ac650
