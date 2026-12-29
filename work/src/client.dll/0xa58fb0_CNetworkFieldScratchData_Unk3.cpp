// src: client.dll:0xa58fb0 (vtable slot 3, 193 B, 3 chunks); server.dll twin 0xb2b430.
// Walks the memory stacks from the last one down: FreeAll(false) each; every stack except the
// first is deleted and FastRemove'd from the vector.
// Canonical recipe: area=engine (14.29.30148, --profile valve, /Ob3 /fp:fast).
#include "source2/networksystem/networkfieldscratchdata.h"

void CNetworkFieldScratchData::Unk_3() {
    for (int i = m_MemoryStacks.Count() - 1; i >= 0; --i) {
        m_MemoryStacks[i]->FreeAll(false);
        if (i != 0) {
            delete m_MemoryStacks[i];
            m_MemoryStacks.FastRemove(i);
        }
    }
}
