// src: RTTI CInterpolatedVarArrayBase; public Source SDK interpolatedvar.h. The value between two entries of the history.
// Bodies: interpolated_var_evaluate.h
#include "source2/interpolated_var_evaluate.h"

template void CInterpolatedVarArrayBase<float, false, true, CGlobalInterpolationLerpFuncs<float>>::EvaluateInterpolation(int, float*, float, InterpSampleState*); // client.dll:0x615a60
template void CInterpolatedVarArrayBase<float, false, true, CGlobalInterpolationLerpFuncs<float>>::InterpolateEntries(float*, float, const InterpSampleEntry_t*, const InterpSampleEntry_t*); // client.dll:0x616520
