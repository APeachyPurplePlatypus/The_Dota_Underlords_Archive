// src: guess - ResponseRules2 simple criterion text formatter (strings " not in ", " in ", "(\"%s\")", "[%f, %f]"; companion to 0xbd2de0_ResponseRules_CriteriaSort.cpp; server.dll:0xbd2930)
#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/utlsymbol.h"

namespace rr2 {

struct CriteriaRange_t {
    float m_flMin;
    float m_flMax;
};

struct CriteriaSimpleEntry_t {
    CUtlSymbol m_nCriterion; // +0x00
    float m_flWeight;        // +0x04
    uint8_t m_bIsSymbol : 1; // +0x08 (bit 0)
    uint8_t m_bNegated : 1;  // +0x08 (bit 1)
    union {
        UtlSymId_t m_nSymbolValue; // +0x0c
        CriteriaRange_t m_Range;   // +0x0c
    };

    void Describe(CUtlBuffer* pBuf, const CUtlSymbolTable* pSymbols) const;
};
static_assert(sizeof(CriteriaSimpleEntry_t) == 0x14, "CriteriaSimpleEntry_t size");

void CriteriaSimpleEntry_t::Describe(CUtlBuffer* pBuf, const CUtlSymbolTable* pSymbols) const {
    pBuf->PutString(pSymbols->String(m_nCriterion));
    pBuf->PutString(m_bNegated ? " not in " : " in ");
    if (m_bIsSymbol) {
        pBuf->Printf("(\"%s\")", pSymbols->String(m_nSymbolValue));
    } else {
        pBuf->Printf("[%f, %f]", m_Range.m_flMin, m_Range.m_flMax);
    }
}

} // namespace rr2
