#pragma once
// src: public SDK tier1/utlvector.h CUtlStringList. The shipped destructor frees each string through the allocator and purges the
//      vector once (client.dll:0x66f91c..0x66f9a8, host.dll:0x2cb860), unlike the PurgeAndDeleteElements of the SDK text.
#include "utlvector.h"

// Owns the strings that V_SplitString allocates.
class CUtlStringList : public CUtlVector<char*, CUtlMemory<char*, int>> {
public:
    ~CUtlStringList() {
        for (int i = 0; i < Count(); i++)
            g_pMemAlloc->Free(Element(i));
    }
};
