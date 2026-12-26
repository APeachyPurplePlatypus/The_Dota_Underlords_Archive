// src: disasm client.dll:0x6d78f0 (410 B), called from 0x6d63a0/0x6d69c0:
//      CUtlHashtable<DACKeyBinding_t, DACKeyCommand_t>::BumpEntry(unsigned int),
//      the developer key table at CDACKeyBindingManager+0x728 (0x44-byte entry).
#include <string.h>

#include "../../include/source2/client_dac_key_bindings.h"
#include "../../include/source2/tier1/utlstablehashtable.h"

struct DACKeyBindingHashFunctor {
    unsigned int operator()(const DACKeyBinding_t& k) const {
        return Mix32HashFunctor()(static_cast<uint32_t>(k.m_nKey) | (static_cast<uint32_t>(k.m_eModifier) << 16));
    }
};

struct DACKeyBindingEqualFunctor {
    bool operator()(const DACKeyBinding_t& a, const DACKeyBinding_t& b) const {
        return a.m_nKey == b.m_nKey && a.m_eModifier == b.m_eModifier;
    }
};

typedef CUtlHashtable<DACKeyBinding_t, DACKeyCommand_t, DACKeyBindingHashFunctor, DACKeyBindingEqualFunctor>
    DACDevKeyTable_t;
static_assert(sizeof(DACDevKeyTable_t::entry_t) == 0x44, "DACDevKeyTable_t::entry_t size");

template void DACDevKeyTable_t::BumpEntry(unsigned int);
