// src: disasm client.dll:0x002ca0 (118 B) - dynamic initializer for 4x CUtlHash (1024 buckets, 0x20 B each)
//      callee client.dll:0x08e7b0 (CUtlHash::CUtlHash), atexit dtor client.dll:0xc708e0

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlhash.h"

// src: guess - empty compare/key functors matching 0x20-byte CUtlHash specialization (client.dll:0x002ca0, 0x08e7b0)
struct CUtlHashCompareFunctor {
    bool operator()(const uint64_t& a, const uint64_t& b) const { return a == b; }
};

struct CUtlHashKeyFunctor {
    unsigned int operator()(const uint64_t& a) const { return static_cast<unsigned int>(a); }
};

// src: guess - 0x20-byte CUtlHash table element initialized with 1024 buckets (client.dll:0x002ca0)
struct CHashTableEntry {
    CHashTableEntry()
        : m_Hash(1024, 0, 0, CUtlHashCompareFunctor(), CUtlHashKeyFunctor()) {}

    CUtlHash<uint64_t, CUtlHashCompareFunctor, CUtlHashKeyFunctor> m_Hash;
};
static_assert(sizeof(CHashTableEntry) == 0x20, "CHashTableEntry size");

static CHashTableEntry s_HashTables[4];
