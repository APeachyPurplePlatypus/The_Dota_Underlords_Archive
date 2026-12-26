// src: RTTI (CInterpolatedVarArrayBase<Vector>, CInterpolatedVarProcedural<float>,
//            CInterpolatedVarProceduralUsingOwnerLerp<CIKInterpolationState/CClothSnapshotState>)
//      disasm client.dll:0x309d90, 0x309cf0, 0x721280, 0x77a550, 0x77b690 (5 roots / 9 .pdata rows, 969 B)
//      reads interpolated_var.h and mathlib_types.h 100% read-only.
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_interpolated_var_ops.h"

// client.dll:0x77a550 (263 B, 3ch), 0x77b690 (284 B, 3ch)
template <typename T, bool ALLOW_STATIC, bool PROCEDURAL, typename LERP_FUNCS>
void CInterpolatedVarArrayOps<T, ALLOW_STATIC, PROCEDURAL, LERP_FUNCS>::SetupProcedural(T* pUnused, uint8_t nType) {
    (void)pUnused;
    this->m_nType = static_cast<uint8_t>((this->m_nType & 0xf8u) | (nType & 7u));
    delete[] this->m_pValue;
    this->m_pValue = new T[this->m_nMaxCountBits & 0x3fu];
    memset(this->m_pValue, 0, static_cast<size_t>(this->m_nMaxCountBits & 0x3fu) * sizeof(T));
}

// client.dll:0x721280 (223 B, CInterpolatedVarProcedural<float>)
template <typename T, bool ALLOW_STATIC, bool PROCEDURAL, typename LERP_FUNCS>
CUtlString CInterpolatedVarArrayOps<T, ALLOW_STATIC, PROCEDURAL, LERP_FUNCS>::FormatFloatValue() {
    int nCount = this->m_nMaxCountBits & 0x3f;
    T* pVal = this->m_pValue;
    CInterpolationLerpFuncs* pFuncs = this->GetLerpFuncs();
    pFuncs->m_pfnCopy(pFuncs->m_pContext, pVal, nCount, this);

    const float* pFloats = this->m_pValue;
    char szBuf[512];
    int nLen = 0;
    int nMax = this->m_nMaxCountBits & 0x3f;
    for (int i = 0; i < nMax; ++i) {
        nLen += V_snprintf(szBuf + nLen, static_cast<int>(sizeof(szBuf)) - nLen, "%8.3f ", static_cast<double>(pFloats[i]));
    }
    if (nLen > 0) {
        szBuf[nLen - 1] = '\0';
    } else {
        szBuf[0] = '\0';
    }
    CUtlString strOut;
    strOut.Set(szBuf);
    return strOut;
}

// client.dll:0x309cf0 (158 B, exact-refs, CInterpolatedVar<Vector>)
template <typename T, bool ALLOW_STATIC, bool PROCEDURAL, typename LERP_FUNCS>
void CInterpolatedVarArrayOps<T, ALLOW_STATIC, PROCEDURAL, LERP_FUNCS>::GetInterpolatedValue(T* pOut) {
    if (this->m_nType & 0x40u) {
        memcpy(pOut, this->m_pValue, static_cast<size_t>(this->m_nMaxCountBits & 0x3fu) * sizeof(T));
    } else {
        for (int i = 0; i < (this->m_nMaxCountBits & 0x3f); ++i) {
            const T& src = this->m_pValue[i];
            pOut[i].x = src.x;
            pOut[i].y = src.y;
            pOut[i].z = src.z;
        }
    }
    this->v35();
}

// client.dll:0x309d90 (41 B, CInterpolatedVar<Vector>)
template <typename T, bool ALLOW_STATIC, bool PROCEDURAL, typename LERP_FUNCS>
void CInterpolatedVarArrayOps<T, ALLOW_STATIC, PROCEDURAL, LERP_FUNCS>::SetInterpolatedValue(const T* pSrc) {
    CopyInterpolatedVectors(this, pSrc, this->m_nMaxCountBits & 0x3f);
    this->v35();
}

// Explicit instantiations for the 5 shipped open client.dll targets
template void CInterpolatedVarArrayOps<Vector, false, false, CGlobalInterpolationLerpFuncs<Vector>>::SetInterpolatedValue(const Vector*);
template void CInterpolatedVarArrayOps<Vector, false, false, CGlobalInterpolationLerpFuncs<Vector>>::GetInterpolatedValue(Vector*);
template CUtlString CInterpolatedVarArrayOps<float, false, true, CGlobalInterpolationLerpFuncs<float>>::FormatFloatValue();
template void CInterpolatedVarArrayOps<CIKInterpolationState, false, true, COwnerInterpolationLerpFuncs<CIKInterpolationState, CSkeletonInstance>>::SetupProcedural(CIKInterpolationState*, uint8_t);
template void CInterpolatedVarArrayOps<CClothSnapshotState, false, true, COwnerInterpolationLerpFuncs<CClothSnapshotState, CModelState>>::SetupProcedural(CClothSnapshotState*, uint8_t);
