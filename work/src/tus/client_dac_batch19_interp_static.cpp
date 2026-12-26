// Reconstructed CInterpolatedVar* static 16-byte zero-initialized descriptor/state getters (19 x 95 B).
// 18 client.dll RVAs + 1 server.dll twin (0x7a8a70) = 1,805 B.
// Area game: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stdint.h>

// src: guess - 16-byte zero-initialized static state descriptor returned by CInterpolatedVar* vtable getters.
// Value-initializing the four 32-bit fields in the default constructor reproduces MSVC's guarded
// `xorps xmm0, xmm0; movdqu [s_State], xmm0` sequence under /d2OptimizeMagicStatics-.
struct InterpolatedVarZeroState {
    int m_nField0;
    int m_nField1;
    int m_nField2;
    int m_nField3;

    InterpolatedVarZeroState()
        : m_nField0()
        , m_nField1()
        , m_nField2()
        , m_nField3()
    {
    }
};

// src: guess - helper function template returning a thread-safe function-local static InterpolatedVarZeroState per slot.
template <typename OwnerTag, int Slot>
InterpolatedVarZeroState* GetInterpolatedVarZeroState() {
    static InterpolatedVarZeroState s_State;
    return &s_State;
}

// Forward-declared tag types matching exact RTTI class names from client.dll / server.dll.
class CAnimGraphHistoryInterpolationHookTag;       // src: RTTI CInterpolatedVarProceduralUsingOwnerLerp<CHistoryId, CAnimGraphHistoryInterpolationHook>
class C_BaseAnimatingOverlayControllerTag;         // src: RTTI CInterpolatedVarProceduralUsingOwnerLerp<AnimationOperationHistory_t, C_BaseAnimatingOverlayController>
class CInterpolatedVarQAngleTag;                   // src: RTTI CInterpolatedVar<QAngle>
class C_BaseAnimatingControllerTag;                // src: RTTI CInterpolatedVarProceduralUsingOwnerLerp<AnimationOperationHistory_t, C_BaseAnimatingController>
class CInterpolatedVarViewOffsetTag;               // src: RTTI CInterpolatedVar<CNetworkViewOffsetVector>
class CInterpolatedVarProceduralFloatTag;          // src: RTTI CInterpolatedVarProcedural<float>
class CGameSceneNodeTransformTag;                  // src: RTTI CInterpolatedVarProceduralUsingOwnerLerp<TransformHistory_t, CGameSceneNode>
class CModelStateClothTag;                         // src: RTTI CInterpolatedVarProceduralUsingOwnerLerp<CClothSnapshotState, CModelState>
class CSkeletonInstanceIKTag;                      // src: RTTI CInterpolatedVarProceduralUsingOwnerLerp<CIKInterpolationState, CSkeletonInstance>
class CCompositeParentSpaceStateTag;               // src: RTTI CInterpolatedVarProcedural<CCompositeParentSpaceState>
class CMeshGroupMaskInfoTag;                       // src: RTTI CInterpolatedVarProcedural<MeshGroupMaskInfo_t>
class CInterpolatedVarVectorTag;                   // src: RTTI CInterpolatedVar<Vector>

// Explicit instantiations (18 client.dll + 1 server.dll twin for MeshGroupMaskInfo_t).
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CAnimGraphHistoryInterpolationHookTag, 0>();  // src: client.dll:0x2cfa90
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<C_BaseAnimatingOverlayControllerTag, 0>();    // src: client.dll:0x2ffbe0
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CInterpolatedVarQAngleTag, 0>();              // src: client.dll:0x309670
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CInterpolatedVarQAngleTag, 1>();              // src: client.dll:0x3096d0
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CInterpolatedVarQAngleTag, 2>();              // src: client.dll:0x309730
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<C_BaseAnimatingControllerTag, 0>();           // src: client.dll:0x60bc40
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CInterpolatedVarViewOffsetTag, 0>();          // src: client.dll:0x616840
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CInterpolatedVarViewOffsetTag, 1>();          // src: client.dll:0x6168a0
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CInterpolatedVarViewOffsetTag, 2>();          // src: client.dll:0x619420
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CInterpolatedVarProceduralFloatTag, 0>();     // src: client.dll:0x71b920
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CGameSceneNodeTransformTag, 0>();             // src: client.dll:0x71b980
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CModelStateClothTag, 0>();                    // src: client.dll:0x777c20
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CSkeletonInstanceIKTag, 0>();                 // src: client.dll:0x777c80
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CCompositeParentSpaceStateTag, 0>();          // src: client.dll:0x777ce0
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CMeshGroupMaskInfoTag, 0>();                  // src: client.dll:0x79af00, server.dll:0x7a8a70
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CInterpolatedVarVectorTag, 0>();              // src: client.dll:0x7e1410
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CInterpolatedVarVectorTag, 1>();              // src: client.dll:0x7e1470
template InterpolatedVarZeroState* GetInterpolatedVarZeroState<CInterpolatedVarVectorTag, 2>();              // src: client.dll:0x7e14d0
