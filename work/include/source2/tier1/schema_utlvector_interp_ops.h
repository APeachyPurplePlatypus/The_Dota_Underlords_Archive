#pragma once
// src: RTTI (.?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@V?$CInterpolatedVarProceduralUsingOwnerLerp@UAnimationOperationHistory_t@@VC_BaseAnimatingOverlayController@@@@V?$CUtlMemory@V?$CInterpolatedVarProceduralUsingOwnerLerp@UAnimationOperationHistory_t@@VC_BaseAnimatingOverlayController@@@@H@@@@@@);
//      disasm client.dll:0x301a90 (5ch CHAININFO, 136 B).
// Standalone Source 2 schema CUtlVector manipulator header for AnimationOperationHistory_t interpolated vars
// (reads frozen source2/tier1/utlvector.h and source2/interpolated_var.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"
#include "source2/interpolated_var.h"

struct AnimationOperationHistory_t;
class C_BaseAnimatingOverlayController;

class CInterpAnimOpHistoryVar
    : public CInterpolatedVarArrayBase<
          AnimationOperationHistory_t,
          false,
          true,
          COwnerInterpolationLerpFuncs<AnimationOperationHistory_t, C_BaseAnimatingOverlayController>> {
public:
    virtual ~CInterpAnimOpHistoryVar();

    CHistoryRingBuffer<AnimationOperationHistory_t> m_InlineHistory; // +0x28..+0x47 (0x20 B)
    C_BaseAnimatingOverlayController* m_pOwner;    // +0x48..+0x4f (0x08 B)
};
static_assert(sizeof(CInterpAnimOpHistoryVar) == 0x50, "CInterpAnimOpHistoryVar size");

typedef CUtlVector<CInterpAnimOpHistoryVar, CUtlMemory<CInterpAnimOpHistoryVar, int>> InterpAnimOpHistoryVec_t;

extern template int InterpAnimOpHistoryVec_t::InsertMultipleBefore(int, int);

class ISchemaUtlVectorInterpManipulator {
public:
    virtual void SetCount(void* pVec, int nCount) = 0;
};

template <typename VecT, typename ElemT>
class CSchemaUtlVectorInterpManipulator : public ISchemaUtlVectorInterpManipulator {
public:
    virtual void SetCount(void* pVecRaw, int nCount) override;
};
