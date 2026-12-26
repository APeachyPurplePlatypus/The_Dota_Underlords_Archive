// src: RTTI (all 15 shipped CInterpolatedVarArrayBase<T, bAllowStatic, bProcedural, LerpFuncs>
//            specializations across client.dll + server.dll: 52 D5a method rows + 33 D5b dtor rows = 85 rows;
//            skips 2 stale-model protoc-3.5.1 IInterpolatedVar rows client:0x259070 / server:0x0b37f0);
//      disasm client.dll:0x255970 (34 B), 0x2559a0 (85 B), 0x258630 (112 B), 0x257e50 (374 B),
//             client.dll:0x2590a0..0x2591c9 (297 B, 3-chunk CHAININFO dtor).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include;
//      reuses read-only tier0_memalloc.h & mathlib_types.h; keeps tier1_containers.h & client_entities.h read-only).

#include "source2/interpolated_var.h"
#include "source2/mathlib_types.h"

struct EnableRenderingInfo_t;
struct MeshGroupMaskInfo_t;
struct TransformHistory_t;
class AnimationOperationHistory_t;
class C_BaseAnimatingController;
class C_BaseAnimatingOverlayController;
class CGameSceneNode;
class CClothSnapshotState;
class CModelState;
class CCompositeParentSpaceState;
class CHistoryId;
class CAnimGraphHistoryInterpolationHook;
class CIKInterpolationState;
class CSkeletonInstance;
class CNetworkViewOffsetVector;

using Lerp_TransformHistory = COwnerInterpolationLerpFuncs<TransformHistory_t, CGameSceneNode>;
using Lerp_AnimOp_Base = COwnerInterpolationLerpFuncs<AnimationOperationHistory_t, C_BaseAnimatingController>;
using Lerp_AnimOp_Overlay = COwnerInterpolationLerpFuncs<AnimationOperationHistory_t, C_BaseAnimatingOverlayController>;
using Lerp_HistoryId = COwnerInterpolationLerpFuncs<CHistoryId, CAnimGraphHistoryInterpolationHook>;
using Lerp_ClothSnapshot = COwnerInterpolationLerpFuncs<CClothSnapshotState, CModelState>;
using Lerp_IKState = COwnerInterpolationLerpFuncs<CIKInterpolationState, CSkeletonInstance>;

#define INST_INTERP_METHODS(T, A, P, L) \
    template int CInterpolatedVarArrayBase<T, A, P, L>::Interpolate(int, float, int, int); \
    template bool CInterpolatedVarArrayBase<T, A, P, L>::CheckInterpolateStatus(int, float, int); \
    template bool CInterpolatedVarArrayBase<T, A, P, L>::ResetAndCopy(int, int); \
    template void CInterpolatedVarArrayBase<T, A, P, L>::FormatDebugHeader(const char*, int, InterpLogHeader*);

#define INST_INTERP_ALL(T, A, P, L) \
    INST_INTERP_METHODS(T, A, P, L) \
    template CInterpolatedVarArrayBase<T, A, P, L>::~CInterpolatedVarArrayBase();

// 9 specializations with both methods + 3-chunk dtor (D5a + D5b = 11 dtor heads across client + server)
INST_INTERP_ALL(EnableRenderingInfo_t, false, true, CGlobalInterpolationLerpFuncs<EnableRenderingInfo_t>)
INST_INTERP_ALL(MeshGroupMaskInfo_t, false, true, CGlobalInterpolationLerpFuncs<MeshGroupMaskInfo_t>)
INST_INTERP_ALL(float, true, true, CGlobalInterpolationLerpFuncs<float>)
INST_INTERP_ALL(float, false, true, CGlobalInterpolationLerpFuncs<float>)
INST_INTERP_ALL(TransformHistory_t, false, true, Lerp_TransformHistory)
INST_INTERP_ALL(AnimationOperationHistory_t, true, true, Lerp_AnimOp_Base)
INST_INTERP_ALL(AnimationOperationHistory_t, false, true, Lerp_AnimOp_Base)
INST_INTERP_ALL(AnimationOperationHistory_t, false, true, Lerp_AnimOp_Overlay)
INST_INTERP_ALL(CHistoryId, false, true, Lerp_HistoryId)

// 6 method-only specializations (D5a)
INST_INTERP_METHODS(CClothSnapshotState, false, true, Lerp_ClothSnapshot)
INST_INTERP_METHODS(CCompositeParentSpaceState, false, true, CGlobalInterpolationLerpFuncs<CCompositeParentSpaceState>)
INST_INTERP_METHODS(CIKInterpolationState, false, true, Lerp_IKState)
INST_INTERP_METHODS(CNetworkViewOffsetVector, false, false, CGlobalInterpolationLerpFuncs<CNetworkViewOffsetVector>)
INST_INTERP_METHODS(QAngle, false, false, CGlobalInterpolationLerpFuncs<QAngle>)
INST_INTERP_METHODS(Vector, false, false, CGlobalInterpolationLerpFuncs<Vector>)
