// src: called by CInterpolatedVarArrayBase<Vector>::SetInterpolatedValue (client.dll:0x309d90) and the function at 0x309c50;
//      the counterpart of GetInterpolatedValue (client.dll:0x309cf0)
#include "source2/client_interpolated_var_ops.h"

typedef CInterpolatedVarArrayOps<Vector, false, false, CGlobalInterpolationLerpFuncs<Vector> > CInterpolatedVectorArray;

// client.dll:0x30ac30 (363 B)
void CopyInterpolatedVectors(void* pVar, const Vector* pSrc, int32_t nCount) {
    CInterpolatedVectorArray* pArray = static_cast<CInterpolatedVectorArray*>(pVar);
    if (pArray->m_nType & 0x40u) {
        memcpy(pArray->m_pValue, pSrc, nCount * sizeof(Vector));
        return;
    }
    // member by member, as Vector::operator= of the public SDK and as in GetInterpolatedValue
    for (int i = 0; i < nCount; ++i) {
        const Vector& src = pSrc[i];
        Vector& dest = pArray->m_pValue[i];
        dest.x = src.x;
        dest.y = src.y;
        dest.z = src.z;
    }
}
