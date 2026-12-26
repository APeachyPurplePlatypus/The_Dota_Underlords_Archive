// src: RTTI CNetworkFieldScratchData (scalar deleting destructor server.dll:0xb1d730, client.dll:0xa4baf0; 289 B, 5 chunks):
//      every memory stack is released and deleted, then the vector is purged.
// Canonical recipe: area=engine (14.29, --profile valve, /Ob3 /fp:fast).
#include "../../include/source2/networksystem/networkfieldscratchdata.h"

CNetworkFieldScratchData::~CNetworkFieldScratchData() {
    for (int i = m_MemoryStacks.Count() - 1; i >= 0; --i) {
        m_MemoryStacks[i]->FreeAll(true);
        delete m_MemoryStacks[i];
    }
    m_MemoryStacks.Purge();
}
