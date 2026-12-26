// src: disasm (client.dll:0x664490, 273 B; callers at 0x63832d / 0x638367 in board-spray manager 0x10ae900)
// CUtlHashMapLarge<PlayerSlot_t, BoardSprayEntry_t>::FreeNodeInBucket(int, int)
// Uses CUtlHashMapLarge::FreeNodeInBucket directly (layout-identical bucket/node fields to CUtlHashMap).

#include "source2/client_dac_worldparticles.h"
#include "source2/client_player_slot.h"
#include "source2/tier1/utlhashmaplarge.h"

// src: disasm (client.dll:0x638444..0x638524, 0x6381e3, 0x664518); guess: name
struct BoardSprayEntry_t {
    PlayerSlot_t m_nPlayerSlot;      // +0x00
    uint8_t m_nSpraySlot;            // +0x01
    const char* m_pszParticleName;   // +0x08
    float m_flX;                     // +0x10
    float m_flY;                     // +0x14
    float m_flStartTime;             // +0x18
    CDacWpParticleLink m_hParticle;  // +0x20
};
static_assert(sizeof(BoardSprayEntry_t) == 0x40, "BoardSprayEntry_t size");
static_assert(offsetof(BoardSprayEntry_t, m_hParticle) == 0x20, "BoardSprayEntry_t::m_hParticle");

typedef CUtlHashMapLarge<PlayerSlot_t, BoardSprayEntry_t> BoardSprayMap_t;
static_assert(sizeof(BoardSprayMap_t::Node_t) == 0x50, "BoardSprayMap_t::Node_t size");
static_assert(offsetof(BoardSprayMap_t::Node_t, m_elem) == 0x08, "BoardSprayMap_t::Node_t::m_elem");
static_assert(offsetof(BoardSprayMap_t::Node_t, m_iNextNode) == 0x48, "BoardSprayMap_t::Node_t::m_iNextNode");

template bool BoardSprayMap_t::FreeNodeInBucket(int iBucket, int iNodeToFree);
