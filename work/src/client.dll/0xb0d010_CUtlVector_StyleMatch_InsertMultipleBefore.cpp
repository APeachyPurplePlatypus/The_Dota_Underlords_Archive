// src: RTTI (.?AVCLabel@panorama@@ in client.dll), caller 0xb133b7 (CLabel range style matching);
//      client.dll:0xb0d010 (376 B, 6ch): CUtlVector<MatchedStyleBlock_t>::InsertMultipleBefore(int, int, const MatchedStyleBlock_t*).
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

namespace panorama {

class CStyleBlock;

// src: guess - 24 B trivially-copyable matched style entry gathered by CLabel range style lookup (client.dll:0xb134c1 -> 0xb0d010)
struct MatchedStyleBlock_t {
    const CStyleBlock* m_pStyleBlock;
    uint32_t m_unSpecificity;
    uint32_t m_unRuleOrder;
    const void* m_pStyleFile;
};
static_assert(sizeof(MatchedStyleBlock_t) == 0x18, "MatchedStyleBlock_t size");

} // namespace panorama

template int CUtlVector<panorama::MatchedStyleBlock_t>::InsertMultipleBefore(
    int elem, int num, const panorama::MatchedStyleBlock_t* pToInsert);
