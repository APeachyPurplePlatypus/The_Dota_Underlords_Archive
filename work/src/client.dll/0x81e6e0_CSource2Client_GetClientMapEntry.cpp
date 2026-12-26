// src: RTTI .?AVCSource2Client@@ (vtable client.dll:0xe82b28, slot 23).
#include "../../include/source2/client_entities.h"
#include "../../include/source2/tier1/utlmap.h"

struct ClientMapEntry_t { // guess: name; 64 bytes, copied whole
    uint64_t m_Unknown[8]; // RULE-EXCEPTION: filler-member, no recorded function reads the fields
};
extern CUtlMap<int, ClientMapEntry_t> g_ClientMapEntries; // src: client.dll:0x10b2fe8 guess: name

// client.dll:0x81e6e0 (251 B)
bool CSource2Client::GetClientMapEntry(unsigned int nKey, ClientMapEntry_t* pOut)
{
    int i = g_ClientMapEntries.FindKey(nKey);
    if (i == g_ClientMapEntries.InvalidIndex())
        return false;
    *pOut = g_ClientMapEntries[i];
    return true;
}
