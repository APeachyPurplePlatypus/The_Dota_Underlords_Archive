// src: RTTI (.?AV?$CInterpolatedVarProcedural@VCCompositeParentSpaceState@@@@ in client.dll);
//      disasm client.dll:0x77f150 (SetStride, 286 B, 6-chunk CHAININFO),
//             client.dll:0x77f270 (~CHistoryRingBuffer, 234 B, 5-chunk CHAININFO),
//             client.dll:0x77ff10 (MoveTo, 385 B, 5-chunk CHAININFO),
//             all called by CInterpolatedVarArrayBase<CCompositeParentSpaceState, ...>::SetHistoryMode (0x779c20)
//             and ~CInterpolatedVarArrayBase (0x77a290) / SetMaxCount (0x77a400);
//      CCompositeParentSpaceState layout (0x40 B) verified in client.dll:0xaf2a30, 0xaf2ab0 (~CPoseData),
//             0x765c50, 0x7661d0, 0x77f2b5..0x77f2f7, and work/src/client.dll/0x786ae0_CInterpolatedVar_More_AddToHead.cpp.

#include <stddef.h>
#include <stdint.h>

#include "source2/interpolated_var_history.h"
#include "source2/mathlib_types.h"
#include "source2/pose_data.h"

// src: RTTI (.?AVCCompositeParentSpaceState@@); 0x40-byte state verified in client.dll:0xaf2a30, 0xaf2ab0,
//      0x765c50, 0x7661d0, and 0x77f2b5..0x77f2f7.
class CCompositeParentSpaceState {
public:
    CPoseData m_Pose;               // +0x00..+0x17
    bool m_bAllocated;              // +0x18 guess: name
    bool m_bHasPayload;             // +0x19 guess: name
    Vector m_vRootOffset;           // +0x1c..+0x27 guess: name
    uint32_t* m_pBoneFlags;         // +0x28 guess: name (freed at 0x77f2b5..0x77f2ce)
    matrix3x4_t* m_pBoneMatrices;   // +0x30 guess: name (freed at 0x77f2d2..0x77f2eb)
    bool m_bHasParent;              // +0x38 guess: name
    bool m_bHasBoneMatrices;        // +0x39 guess: name
    bool m_bDirty;                  // +0x3a guess: name

    // src: guess - base pose payload cleanup (client.dll:0xaf2ab0)
    void DestroyPoseData();

    ~CCompositeParentSpaceState() {
        if (m_pBoneFlags) {
            g_pMemAlloc->Free(m_pBoneFlags);
            m_pBoneFlags = nullptr;
        }
        if (m_pBoneMatrices) {
            g_pMemAlloc->Free(m_pBoneMatrices);
            m_pBoneMatrices = nullptr;
        }
        DestroyPoseData();
    }
};
static_assert(offsetof(CCompositeParentSpaceState, m_vRootOffset) == 0x1c, "CCompositeParentSpaceState::m_vRootOffset");
static_assert(offsetof(CCompositeParentSpaceState, m_pBoneFlags) == 0x28, "CCompositeParentSpaceState::m_pBoneFlags");
static_assert(offsetof(CCompositeParentSpaceState, m_pBoneMatrices) == 0x30, "CCompositeParentSpaceState::m_pBoneMatrices");
static_assert(sizeof(CCompositeParentSpaceState) == 0x40, "CCompositeParentSpaceState size");

template CHistoryRingBuffer<CCompositeParentSpaceState>::~CHistoryRingBuffer();
template void CHistoryRingBuffer<CCompositeParentSpaceState>::SetStride(int);
template void CHistoryRingBuffer<CCompositeParentSpaceState>::MoveTo(CHistoryRingBuffer<CCompositeParentSpaceState>&);
