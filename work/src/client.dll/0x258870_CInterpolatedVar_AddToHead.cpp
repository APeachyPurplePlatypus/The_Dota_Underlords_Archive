// The history of the interpolated variables: a new entry, and the entries that fill the gap before it.
// src: RTTI CInterpolatedVarArrayBase; public Source SDK interpolatedvar.h (AddToHead). Bodies: interpolated_var_entries.h
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/mathlib/vector.h"
#include "source2/client_interpolated_var_owner_lerp.h"
#include "source2/interpolated_var_entries.h"
#include "source2/interpolated_var_value_types.h"

template int CInterpolatedVarArrayBase<EnableRenderingInfo_t, false, true, CGlobalInterpolationLerpFuncs<EnableRenderingInfo_t>>::FillGap(int, int, int); // client.dll:0x258870, server.dll:0x0b2ff0
template void CInterpolatedVarArrayBase<EnableRenderingInfo_t, false, true, CGlobalInterpolationLerpFuncs<EnableRenderingInfo_t>>::AddToHead(int, int, const EnableRenderingInfo_t*, bool); // client.dll:0x258b70, server.dll:0x0b32f0
template int CInterpolatedVarArrayBase<MeshGroupMaskInfo_t, false, true, CGlobalInterpolationLerpFuncs<MeshGroupMaskInfo_t>>::FillGap(int, int, int); // client.dll:0x79da10, server.dll:0x7ac100
template void CInterpolatedVarArrayBase<MeshGroupMaskInfo_t, false, true, CGlobalInterpolationLerpFuncs<MeshGroupMaskInfo_t>>::AddToHead(int, int, const MeshGroupMaskInfo_t*, bool); // client.dll:0x79dd10, server.dll:0x7ac400
template int CInterpolatedVarArrayBase<Vector, false, false, CGlobalInterpolationLerpFuncs<Vector>>::FillGap(int, int, int); // client.dll:0x30c7f0
template void CInterpolatedVarArrayBase<Vector, false, false, CGlobalInterpolationLerpFuncs<Vector>>::AddToHead(int, int, const Vector*, bool); // client.dll:0x30c340
template int CInterpolatedVarArrayBase<float, false, true, CGlobalInterpolationLerpFuncs<float>>::FillGap(int, int, int); // client.dll:0x615770
template void CInterpolatedVarArrayBase<float, false, true, CGlobalInterpolationLerpFuncs<float>>::AddToHead(int, int, const float*, bool); // client.dll:0x6143a0
template int CInterpolatedVarArrayBase<TransformHistory_t, false, true, COwnerInterpolationLerpFuncs<TransformHistory_t, CGameSceneNode>>::FillGap(int, int, int); // client.dll:0x7312f0
template void CInterpolatedVarArrayBase<TransformHistory_t, false, true, COwnerInterpolationLerpFuncs<TransformHistory_t, CGameSceneNode>>::AddToHead(int, int, const TransformHistory_t*, bool); // client.dll:0x72c000
template int CInterpolatedVarArrayBase<CHistoryId, false, true, COwnerInterpolationLerpFuncs<CHistoryId, CAnimGraphHistoryInterpolationHook>>::FillGap(int, int, int); // client.dll:0x2f1060
template void CInterpolatedVarArrayBase<CHistoryId, false, true, COwnerInterpolationLerpFuncs<CHistoryId, CAnimGraphHistoryInterpolationHook>>::AddToHead(int, int, const CHistoryId*, bool); // client.dll:0x2ea5f0
