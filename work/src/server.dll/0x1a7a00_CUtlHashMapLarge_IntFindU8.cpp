// src: guess - server.dll:0x1a7a00 (CUtlHashMapLarge<int, void*>::Find wrapper taking const uint8_t&)
#include <stdint.h>
#include "source2/tier1/utlhashmaplarge.h"

class CMapOwner1a7a00 {
public:
    void* FindEntry(const uint8_t& key) const;

    uint8_t m_header[0x3c0];
    CUtlHashMapLarge<int, void*> m_map;
};
static_assert(offsetof(CMapOwner1a7a00, m_map) == 0x3c0, "m_map offset");

void* CMapOwner1a7a00::FindEntry(const uint8_t& key) const {
    return m_map.FindElement(key, nullptr);
}
