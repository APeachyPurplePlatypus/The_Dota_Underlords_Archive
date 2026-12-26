// The caption files of CSoundEmitterSystem (+0x98)
// src: server.dll:0x9631e0, client.dll:0x8b7c80; public Source SDK 2013 game/shared/SoundEmitterSystem.cpp
//      (CUtlVector<AsyncCaption_t> m_ServerCaptions: a tree of requested blocks and a caption directory per file)
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlorderedmap.h"

extern template class CUtlOrderedSet<UtlOrderedMapPair_t<const char*, void*>, uint16_t>; // src: server.dll:0x09a1e0

// guess: that the element is the SDK's AsyncCaption_t; its size (0x70), the tree with 24-byte nodes and the vector show in
// the code. The tree carries the type of the recorded destructor (server.dll:0x09a1e0), not the SDK's BlockInfo_t.
struct AsyncCaption_t {
    CUtlOrderedSet<UtlOrderedMapPair_t<const char*, void*>, uint16_t> m_RequestedBlocks; // +0x00
    CUtlVector<int> m_CaptionDirectory;                                                  // +0x28 guess: element type
    uint64_t m_Unreferenced40[6];                                                        // +0x40 guess: header and file name
};
static_assert(sizeof(AsyncCaption_t) == 0x70, "AsyncCaption_t size");

template void CUtlVector<AsyncCaption_t>::Purge();
