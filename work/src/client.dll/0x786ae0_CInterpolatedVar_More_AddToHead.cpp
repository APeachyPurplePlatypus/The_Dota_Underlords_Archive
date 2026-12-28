// src: RTTI CInterpolatedVarArrayBase specializations in client.dll:
//   - CIKInterpolationState / CSkeletonInstance: client.dll:0x7888f0 FillGap (807 B), 0x786ae0 AddToHead (593 B)
//   - CClothSnapshotState / CModelState:         client.dll:0x788f60 FillGap (684 B), 0x786d40 AddToHead (497 B)
//   - CCompositeParentSpaceState:                client.dll:0x7885b0 FillGap (821 B)
//   - AnimationOperationHistory_t / C_BaseAnimatingController:
//                                                client.dll:0x2a59d0 FillGap (812 B), 0x2a5600 AddToHead (604 B)
// Bodies in work/include/source2/interpolated_var_entries.h; CIKInterpolationState & CClothSnapshotState in client_interpolated_var_ops.h.
// Canonical recipe: game + /volatileMetadata- (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include),
// matching work/src/client.dll/0x258870_CInterpolatedVar_AddToHead.cpp.

#include <stddef.h>
#include <stdint.h>

#include "source2/client_interpolated_var_ops.h"
#include "source2/client_interpolated_var_owner_lerp.h"
#include "source2/interpolated_var_entries.h"
#include "source2/pose_data.h"

class CModelState;
class CSkeletonInstance;
class C_BaseAnimatingController;

// src: RTTI (.?AVAnimationOperationHistory_t@@); layout verified by client.dll:0x2a2bc0 (default ctor) and 0x29cdf0 (operator==)
class AnimationOperationHistory_t {
public:
    bool operator==(const AnimationOperationHistory_t& rhs) const; // src: client.dll:0x29cdf0

    int32_t m_hSequence;       // +0x00
    float m_flCycle;           // +0x04
    float m_flPlaybackRate;    // +0x08
    int32_t m_nFlags;          // +0x0c
    float m_flDuration;        // +0x10
    int32_t m_nSequenceParity; // +0x14
    uint16_t m_nOperationId;   // +0x18
    bool m_bActive;            // +0x1a
};
static_assert(sizeof(AnimationOperationHistory_t) == 0x1c, "AnimationOperationHistory_t size");

// src: RTTI (.?AVCCompositeParentSpaceState@@); 0x40-byte state verified in client.dll:0xaf2a30 (leaf base ctor
//      zeroing +0x00..+0x19 and 12-byte Vector +0x1c..+0x27), 0x780181..0x780196 (GrowToSize zeroing +0x28, +0x30,
//      +0x38..+0x3a), 0xaf3980, 0xaf30b0, 0x765c50 (operator=), and 0x7661d0 (allocates bone flags/matrices).
struct CCompositeParentSpaceState {
    CPoseData m_Pose;               // +0x00..+0x17 (0x18 B; model handle, transforms, valid bitvec; 0xaf2a30, 0xaf30b0)
    bool m_bAllocated;              // +0x18 guess: name (zeroed at 0xaf2a3d; 0xaf3988, 0xaf39cf)
    bool m_bHasPayload;             // +0x19 guess: name (zeroed at 0xaf2a3d; 0x765ceb, 0xaf3df0)
    Vector m_vRootOffset;           // +0x1c..+0x27 guess: name (12-byte region zeroed by client.dll:0xaf2a41..0xaf2a45)
    uint32_t* m_pBoneFlags;         // +0x28 guess: name (4 B/bone alloc at 0x76621c, freed at 0x765c93)
    matrix3x4_t* m_pBoneMatrices;   // +0x30 guess: name (0x30 B/bone alloc at 0x766299, freed at 0x765cb0)
    bool m_bHasParent;              // +0x38 guess: name (zeroed at 0x780191; 0x765c65, 0x7661f1)
    bool m_bHasBoneMatrices;        // +0x39 guess: name (zeroed at 0x780191; 0x765c58, 0x766267)
    bool m_bDirty;                  // +0x3a guess: name (zeroed by GrowToSize at client.dll:0x780196)

    CCompositeParentSpaceState();
    ~CCompositeParentSpaceState();
    CCompositeParentSpaceState& operator=(const CCompositeParentSpaceState& src); // src: client.dll:0x765c50
};
static_assert(offsetof(CCompositeParentSpaceState, m_vRootOffset) == 0x1c, "CCompositeParentSpaceState::m_vRootOffset");
static_assert(offsetof(CCompositeParentSpaceState, m_pBoneFlags) == 0x28, "CCompositeParentSpaceState::m_pBoneFlags");
static_assert(offsetof(CCompositeParentSpaceState, m_pBoneMatrices) == 0x30, "CCompositeParentSpaceState::m_pBoneMatrices");
static_assert(offsetof(CCompositeParentSpaceState, m_bHasParent) == 0x38, "CCompositeParentSpaceState::m_bHasParent");
static_assert(offsetof(CCompositeParentSpaceState, m_bDirty) == 0x3a, "CCompositeParentSpaceState::m_bDirty");
static_assert(sizeof(CCompositeParentSpaceState) == 0x40, "CCompositeParentSpaceState size");

template int CInterpolatedVarArrayBase<CIKInterpolationState, false, true, COwnerInterpolationLerpFuncs<CIKInterpolationState, CSkeletonInstance>>::FillGap(int, int, int);
template void CInterpolatedVarArrayBase<CIKInterpolationState, false, true, COwnerInterpolationLerpFuncs<CIKInterpolationState, CSkeletonInstance>>::AddToHead(int, int, const CIKInterpolationState*, bool);

template int CInterpolatedVarArrayBase<CClothSnapshotState, false, true, COwnerInterpolationLerpFuncs<CClothSnapshotState, CModelState>>::FillGap(int, int, int);
template void CInterpolatedVarArrayBase<CClothSnapshotState, false, true, COwnerInterpolationLerpFuncs<CClothSnapshotState, CModelState>>::AddToHead(int, int, const CClothSnapshotState*, bool);

template int CInterpolatedVarArrayBase<CCompositeParentSpaceState, false, true, CGlobalInterpolationLerpFuncs<CCompositeParentSpaceState>>::FillGap(int, int, int);

template int CInterpolatedVarArrayBase<AnimationOperationHistory_t, true, true, COwnerInterpolationLerpFuncs<AnimationOperationHistory_t, C_BaseAnimatingController>>::FillGap(int, int, int);
template void CInterpolatedVarArrayBase<AnimationOperationHistory_t, true, true, COwnerInterpolationLerpFuncs<AnimationOperationHistory_t, C_BaseAnimatingController>>::AddToHead(int, int, const AnimationOperationHistory_t*, bool);
