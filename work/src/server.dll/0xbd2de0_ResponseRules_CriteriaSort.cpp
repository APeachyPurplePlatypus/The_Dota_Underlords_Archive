// src: public SDK tier1/utlvector.h CUtlVector::Sort; the caller (server.dll:0xbd2a14 part) sorts the 20-byte simple criteria of a response rule
#include "../../include/source2/tier1/utlsymbol.h"
#include "../../include/source2/tier1/utlvector.h"

namespace rr2 {
// guess: all names. The bubble sort copies the flags bit by bit and the value both as one float and as a range, so the
// element has an assignment operator of its own (server.dll:0xbd2e88..0xbd2f27).
struct CriteriaRange_t {
    float m_flMin;
    float m_flMax;
};

struct CriteriaSimpleEntry_t {
    CriteriaSimpleEntry_t(const CriteriaSimpleEntry_t& other) { *this = other; }
    CriteriaSimpleEntry_t& operator=(const CriteriaSimpleEntry_t& other) {
        m_nCriterion = other.m_nCriterion;
        m_flWeight = other.m_flWeight;
        m_bRequired = other.m_bRequired;
        m_bRange = other.m_bRange;
        m_flValue = other.m_flValue;
        m_Range = other.m_Range;
        return *this;
    }

    CUtlSymbol m_nCriterion; // +0x00
    float m_flWeight;        // +0x04
    uint8_t m_bRequired : 1; // +0x08
    uint8_t m_bRange : 1;
    union {
        float m_flValue;         // +0x0c
        CriteriaRange_t m_Range; // +0x0c
    };
};
static_assert(sizeof(CriteriaSimpleEntry_t) == 0x14, "CriteriaSimpleEntry_t size");
} // namespace rr2

// server.dll:0xbd2de0
template void CUtlVector<rr2::CriteriaSimpleEntry_t>::Sort(int(__cdecl*)(const rr2::CriteriaSimpleEntry_t*, const rr2::CriteriaSimpleEntry_t*));
