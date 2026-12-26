// Storage of the response rules: compacting and measuring the criteria arrays of a rule.
// src: callers in rr2::CResponseRuleBuilder (server.dll:0xbd2a14 calls 0xbd2820 before it commits a rule) and rr2::CResponseDB::CalcSize (server.dll:0xbd37e0). guess: names.
#include "source2/gcsdk_rr2_helpers_p22.h"

namespace rr2 {

// server.dll:0xbd2820
void CResponseRuleBuilder::CompactRule() {
    m_pCurRule->m_SimpleRequired.Compact();
    m_pCurRule->m_ComplexReq.Compact();
    m_pCurRule->m_SimpleOptional.Compact();
    m_pCurRule->m_ComplexOpt.Compact();
}

// server.dll:0xbd2bc0
int64_t ResponseRuleElem::CalcSize() const {
    return sizeof(*this) + (m_pResponse ? m_pResponse->CalcSize() : 0) + m_SimpleRequired.CalcSize() + m_ComplexReq.CalcSize() +
           m_SimpleOptional.CalcSize() + m_ComplexOpt.CalcSize();
}

} // namespace rr2
