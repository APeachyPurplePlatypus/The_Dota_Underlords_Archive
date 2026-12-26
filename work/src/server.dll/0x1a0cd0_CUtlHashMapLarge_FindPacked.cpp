// src: guess - server.dll:0x1a0cd0 (CUtlHashMapLarge<uint32_t, void*>::Find wrapper with packed uint16+uint8 key)
#include <stdint.h>
#include "source2/tier1/utlhashmaplarge.h"

class CMapOwner1a0cd0 {
public:
    void* FindEntry(uint16_t hi, uint8_t lo) const;

    uint8_t m_header[0xa8];
    CUtlHashMapLarge<uint32_t, void*> m_map;
};
static_assert(offsetof(CMapOwner1a0cd0, m_map) == 0xa8, "m_map offset");

void* CMapOwner1a0cd0::FindEntry(uint16_t hi, uint8_t lo) const {
    uint32_t key = ((uint32_t)hi << 16) | (uint32_t)lo;
    return m_map.FindElement(key, nullptr);
}
