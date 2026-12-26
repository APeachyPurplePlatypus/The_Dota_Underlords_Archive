#pragma once
// A KeyValues tree with a memory pool of its own. src: server.dll:0xbdfa90 (destructor), 0xbe58c0, 0xbe33b0, 0xbe4650;
//      each loader asks KeyValuesSystem() for a pool, makes it current while the tree is built, and returns the pair.
// guess: all names; the public SDK has no such class.
#include <stddef.h>

#include "keyvalues.h"

class CPooledKeyValues {
public:
    ~CPooledKeyValues(); // src: server.dll:0xbdfa90 (37 B), client.dll:0xbfc810

    static CPooledKeyValues* LoadFromBinary(bool bUsesEscapeSequences, CUtlBuffer& buffer); // src: server.dll:0xbe58c0
    static CPooledKeyValues* LoadFromBuffer(bool bUsesEscapeSequences, const char* resourceName, CUtlBuffer& buf,
                                            IBaseFileSystem* pFileSystem = nullptr, const char* pPathID = nullptr,
                                            GetSymbolProc_t pfnEvaluateSymbolProc = nullptr,
                                            IKeyValuesErrorSpew* pErrorSpew = nullptr); // src: server.dll:0xbe33b0
    // MakeCopy, then MergeFrom, inside the new pool
    static CPooledKeyValues* CopyAndMerge(const KeyValues* pSource, KeyValues* pMerge,
                                          KeyValues::MergeKeyValuesOp_t eOp); // src: server.dll:0xbe4650, client.dll:0xc01610

    KeyValues* m_pKeyValues; // +0x00
    void* m_pPool;           // +0x08
};
static_assert(sizeof(CPooledKeyValues) == 0x10, "CPooledKeyValues size");
