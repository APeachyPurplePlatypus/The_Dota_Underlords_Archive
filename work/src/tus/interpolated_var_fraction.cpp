// src: RTTI (7 shipped CInterpolatedVarArrayBase<T, bAllowStatic, bProcedural, LerpFuncs>::GetInterpolationFraction
//            specializations in client.dll:
//            0x2585c0 float, 0x2a2e90 AnimationOperationHistory_t/C_BaseAnimatingController,
//            0x30a990 Vector, 0x618750 TransformHistory_t/CGameSceneNode,
//            0x77a220 CCompositeParentSpaceState, 0x77b300 CIKInterpolationState/CSkeletonInstance,
//            0x77c4e0 CClothSnapshotState/CModelState; 103 B x7).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include /Iwork/include/source2).

#include "source2/interpolated_var.h"
#include "source2/mathlib_types.h"

struct TransformHistory_t;
class AnimationOperationHistory_t;
class C_BaseAnimatingController;
class CGameSceneNode;
class CClothSnapshotState;
class CModelState;
class CCompositeParentSpaceState;
class CIKInterpolationState;
class CSkeletonInstance;

using Lerp_TransformHistory = COwnerInterpolationLerpFuncs<TransformHistory_t, CGameSceneNode>;
using Lerp_AnimOp_Base = COwnerInterpolationLerpFuncs<AnimationOperationHistory_t, C_BaseAnimatingController>;
using Lerp_ClothSnapshot = COwnerInterpolationLerpFuncs<CClothSnapshotState, CModelState>;
using Lerp_IKState = COwnerInterpolationLerpFuncs<CIKInterpolationState, CSkeletonInstance>;

template float CInterpolatedVarArrayBase<float, false, true, CGlobalInterpolationLerpFuncs<float>>::GetInterpolationFraction(int, float, int);
template float CInterpolatedVarArrayBase<AnimationOperationHistory_t, true, true, Lerp_AnimOp_Base>::GetInterpolationFraction(int, float, int);
template float CInterpolatedVarArrayBase<Vector, false, false, CGlobalInterpolationLerpFuncs<Vector>>::GetInterpolationFraction(int, float, int);
template float CInterpolatedVarArrayBase<TransformHistory_t, false, true, Lerp_TransformHistory>::GetInterpolationFraction(int, float, int);
template float CInterpolatedVarArrayBase<CCompositeParentSpaceState, false, true, CGlobalInterpolationLerpFuncs<CCompositeParentSpaceState>>::GetInterpolationFraction(int, float, int);
template float CInterpolatedVarArrayBase<CIKInterpolationState, false, true, Lerp_IKState>::GetInterpolationFraction(int, float, int);
template float CInterpolatedVarArrayBase<CClothSnapshotState, false, true, Lerp_ClothSnapshot>::GetInterpolationFraction(int, float, int);
