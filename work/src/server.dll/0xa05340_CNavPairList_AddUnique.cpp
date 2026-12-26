// src: disasm (server.dll:0xa05340..0xa05478, 312 B, 5 CHAININFO chunks);
//      called by nav obstacle/mesh builder (server.dll:0xa20114).
// src: guess - CNavPairList::AddUnique (unique 12-byte entry insertion into CUtlVector comparing first two dwords).

#include <stdint.h>

#include "source2/tier1/utlvector.h"

// src: guess - 12-byte nav key/value entry compared by its first two 32-bit fields
struct NavPairEntry_t {
    uint32_t m_nFirst;  // +0x00
    uint32_t m_nSecond; // +0x04
    uint32_t m_nValue;  // +0x08

    bool operator==(const NavPairEntry_t& other) const {
        return m_nFirst == other.m_nFirst && m_nSecond == other.m_nSecond;
    }
};
static_assert(sizeof(NavPairEntry_t) == 0x0c, "NavPairEntry_t size");

class CNavPairList {
public:
    void AddUnique(const NavPairEntry_t& entry);

    CUtlVector<NavPairEntry_t> m_Entries;
};

// server.dll:0xa05340 (312 B)
void CNavPairList::AddUnique(const NavPairEntry_t& entry) {
    if (m_Entries.Find(entry) == -1) {
        m_Entries.AddToTail(entry);
    }
}
