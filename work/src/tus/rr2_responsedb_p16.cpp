// Reconstructed Source 2 Translation Unit: server rr2::CResponseDB & CriteriaComplexRef_t (Phase 16 Track B).
// src: server.dll:0xbd3850 (rr2::CResponseDB::Reserve, 120 B),
//      server.dll:0xbd38d0 (rr2::CriteriaComplexRef_t::~CriteriaComplexRef_t, 68 B, exact-refs).
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`).

#include "source2/rr2_responsedb_p16.h"

namespace rr2 {

void CResponseDB::Reserve(int nRules) {
    m_Rules.EnsureCapacityExact(nRules);
}

CriteriaComplexRef_t::~CriteriaComplexRef_t() {
    IRefCountedCriterion* p = m_pCriterion;
    if (p && _InterlockedDecrement(&p->m_nRefCount) == 0) {
        if (p->OnFinalRelease()) {
            delete p;
        }
    }
}

} // namespace rr2
