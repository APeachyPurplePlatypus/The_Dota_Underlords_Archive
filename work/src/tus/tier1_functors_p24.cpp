// src: public/tier1/functors.h (CFunctorRefCounted via frozen tier1/functor_refcounted.h);
//      verified against client.dll:0xc149e0 (61 B, exact-refs), 0xc14a20 (60 B, exact-refs).
// Canonical recipe: 14.29.30037 --profile valve -- /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src.

#include "source2/tier1_functors_p24.h"

void CFunctorInvokePtrMid::Invoke() {
    m_pfn(m_pObj, m_a1, m_a2, m_a3, m_a4, m_p5, m_a6, m_a7);
}

void CFunctorInvokePtrFirst::Invoke() {
    m_pfn(m_pObj, m_p1, m_a2, m_a3, m_a4, m_a5, m_a6, m_a7);
}
