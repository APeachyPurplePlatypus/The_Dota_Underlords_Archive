// src: disasm server.dll:0x374b40 (CUtlHashMapLarge<uint8_t, CUtlVector<void*>>::Find, 260 B, 1 chunk);
//      called on global map server.dll:0x12757d0 (40-byte nodes: uint8_t key +0x00, CUtlVector<void*> value +0x08, m_iNextNode +0x20);
//      hashes 1-byte key via MurmurHash3_32(seed 1047, server.dll:0xbdf820).
#include <stdint.h>
#include "source2/tier1/utlhashmaplarge.h"

struct CNodeKeyEquals {
    bool operator()(const uint8_t& lhs, const uint8_t& rhs) const { return rhs == lhs; }
};

template int CUtlHashMapLarge<uint8_t, CUtlVector<void*>, CNodeKeyEquals>::Find(const uint8_t&) const;
