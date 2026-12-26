#include "source2/server_filter_multiple.h"

// src: guess - shared slot 93 applies the filter's negation to the damage test.
// CFilterMultiple dispatches slot 211 to server.dll:0x837fa0.
bool CBaseFilter::PassesDamageFilter(const CTakeDamageInfo& info) {
    bool passed = PassesDamageFilterImpl(info);
    return m_bNegated ? !passed : passed;
}
