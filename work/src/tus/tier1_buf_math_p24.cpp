// src: public/tier1/utlvector.h, public/mathlib/mathlib.h;
//      imp:tier0.dll!V_cosf, imp:tier0.dll!V_sinf, imp:tier0.dll!AssertMsg_ConditionFailed;
//      verified against server.dll:0xb3d8b0, 0xb10080, 0xb51910 &
//                       client.dll:0xa6f020, 0xa44850, 0xa9ac40.
// Canonical recipe: 14.29.30037 --profile valve -- /Iwork/include.

#include "source2/tier1_buf_math_p24.h"

// 1. CUtlVectorEntry24Ops::EnsureEntryCapacity (server:0xb3d8b0 / client:0xa6f020, 107 B x2)
void CUtlVectorEntry24Ops::EnsureEntryCapacity(int nNum) {
    if (m_Memory.m_nAllocationCount >= nNum) {
        return;
    }
    int nExt = m_Memory.m_nGrowSize & CUtlMemory<CUtlVectorEntry24>::EXTERNAL_FLAGS;
    if (nExt & ~CUtlMemory<CUtlVectorEntry24>::EXTERNAL_CONST_BUFFER_MARKER) {
        return;
    }
    m_Memory.m_pMemory = static_cast<CUtlVectorEntry24*>(UtlMemory_Realloc(
        m_Memory.m_pMemory, nExt == 0,
        static_cast<int64_t>(nNum) * sizeof(CUtlVectorEntry24),
        static_cast<int64_t>(m_Memory.m_nAllocationCount) * sizeof(CUtlVectorEntry24)));
    if (m_Memory.m_nGrowSize & CUtlMemory<CUtlVectorEntry24>::EXTERNAL_FLAGS) {
        m_Memory.m_nGrowSize &= CUtlMemory<CUtlVectorEntry24>::GROW_MASK;
    }
    m_Memory.m_nAllocationCount = nNum;
}

// 2. EvalPolarCoordScaled (server:0xb10080 / client:0xa44850, 160 B x2, exact-refs)
Vector2D& EvalPolarCoordScaled(const PolarCoord2D_t* pCoords, Vector2D& vOut, int nIndex, float flScale) {
    const float kDegToRad = 0.01745329238474369f;
    float flR = pCoords[nIndex].m_flRadius;
    float flX = V_cosf(pCoords[nIndex].m_flAngleDeg * kDegToRad) * flR;
    float flY = V_sinf(pCoords[nIndex].m_flAngleDeg * kDegToRad) * pCoords[nIndex].m_flRadius;
    vOut.x = flX * flScale;
    vOut.y = flY * flScale;
    return vOut;
}

namespace GCSDK {

// 3. FindMsgHandlerById (server:0xb51910 / client:0xa9ac40, 138 B x2)
void* FindMsgHandlerById(int32_t nMsgID) {
    if (g_bMsgHandlerTableDirty) {
        if (AssertMsg_ConditionFailed(&g_MsgHandlerAssertLoc, nullptr)) {
            __debugbreak();
        }
    }
    int32_t nLo = 0;
    int32_t nHi = g_nMsgHandlerCount - 1;
    int32_t nFound = -1;
    while (nLo <= nHi) {
        int32_t nMid = (nHi + nLo) >> 1;
        int32_t nCurId = g_pMsgHandlerEntries[nMid].m_nMsgID;
        if (nCurId < nMsgID) {
            nLo = nMid + 1;
        } else if (nCurId > nMsgID) {
            nHi = nMid - 1;
        } else {
            nFound = nMid;
            break;
        }
    }
    if (nFound != -1) {
        CMsgHandlerEntry* pEntry = &g_pMsgHandlerEntries[nFound];
        if (pEntry) {
            return pEntry->m_pHandler;
        }
    }
    return nullptr;
}

} // namespace GCSDK
