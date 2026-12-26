// src: called three times by client.dll:0x2a8b60 with the count and the memory of a source vector and the CUtlVector at +0x288
//      of its target; the resize is that of the public SDK's CUtlVector::operator= (tier1/utlvector.h)
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/mathlib_types.h"
#include "source2/tier1/utlvector.h"

// client.dll:0x2d0670 (359 B) guess: name
void CopyVectorArray(CUtlVector<Vector>& vecDest, const Vector* pSrc, int nCount) {
    vecDest.SetCountNonDestructively(nCount);
    if (pSrc) {
        for (int i = 0; i < nCount; ++i)
            vecDest[i] = pSrc[i];
    }
}
