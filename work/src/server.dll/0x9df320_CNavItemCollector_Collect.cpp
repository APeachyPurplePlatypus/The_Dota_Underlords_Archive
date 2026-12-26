// src: disasm (server.dll:0x9df320..0x9df442, 290 B, 5 CHAININFO chunks);
//      uses MSVC std::function 64-byte layout (impl at +0x38, _Do_call slot 2 +0x10) matching navlib_volumes.h.
// src: guess - CNavItemCollector::Visit (filters 12-byte nav item via optional std::function, appends to CUtlVector).

#include <stdint.h>
#include <functional>

#include "source2/tier1/utlvector.h"

// src: guess - 12-byte nav element collected by callback
struct NavCollectedEntry_t {
    uint32_t m_nFirst;  // +0x00
    uint32_t m_nSecond; // +0x04
    uint32_t m_nThird;  // +0x08
};
static_assert(sizeof(NavCollectedEntry_t) == 0x0c, "NavCollectedEntry_t size");

struct CNavItemCollector {
    CUtlVector<NavCollectedEntry_t>* m_pOut;                  // +0x00
    std::function<int(const NavCollectedEntry_t&)> m_fnFilter; // +0x08..+0x48

    int Visit(const NavCollectedEntry_t& entry);
};
static_assert(sizeof(CNavItemCollector) == 0x48, "CNavItemCollector size");

// server.dll:0x9df320 (290 B)
int CNavItemCollector::Visit(const NavCollectedEntry_t& entry) {
    int nResult = m_fnFilter ? m_fnFilter(entry) : 1;
    if (nResult == 2) {
        return 1;
    }
    m_pOut->AddToTail(entry);
    return nResult;
}
