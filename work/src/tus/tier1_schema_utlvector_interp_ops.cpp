// src: RTTI (.?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@V?$CInterpolatedVarProceduralUsingOwnerLerp@UAnimationOperationHistory_t@@VC_BaseAnimatingOverlayController@@@@V?$CUtlMemory@V?$CInterpolatedVarProceduralUsingOwnerLerp@UAnimationOperationHistory_t@@VC_BaseAnimatingOverlayController@@@@H@@@@@@);
//      disasm client.dll:0x301a90 (5ch CHAININFO, 136 B).
// Reconstructed Source 2 Translation Unit: schema CUtlVector manipulator for AnimationOperationHistory_t interpolated vars
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/tier1/schema_utlvector_interp_ops.h"

template <typename VecT, typename ElemT>
void CSchemaUtlVectorInterpManipulator<VecT, ElemT>::SetCount(void* pVecRaw, int nCount) { // src: client.dll:0x301a90 (5ch, 136 B)
    VecT* pVec = static_cast<VecT*>(pVecRaw);
    int nDelta = nCount - pVec->m_Size;
    if (nDelta > 0) {
        pVec->InsertMultipleBefore(pVec->m_Size, nDelta);
    } else if (nDelta < 0) {
        int nRemove = -nDelta;
        int i = pVec->m_Size - nRemove;
        while (i < pVec->m_Size) {
            pVec->m_Memory[i].~ElemT();
            ++i;
        }
        pVec->m_Size -= nRemove;
    }
}

template void CSchemaUtlVectorInterpManipulator<InterpAnimOpHistoryVec_t, CInterpAnimOpHistoryVar>::SetCount(void*, int);
