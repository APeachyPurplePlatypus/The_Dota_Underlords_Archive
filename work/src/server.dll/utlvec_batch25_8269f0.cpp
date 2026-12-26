// src: guess - AddToTail on global CUtlVector<int32_t> (server.dll:0x8269f0, client.dll:0x87a00)
#include <cstdint>
#include "source2/tier1/utlvector.h"

extern CUtlVector<int32_t> g_vecInts;

class CIntListOwner {
public:
    int Add(const int32_t& val) {
        return g_vecInts.AddToTail(val);
    }
};

int ForceAdd(CIntListOwner* p, const int32_t& val) { return p->Add(val); }
