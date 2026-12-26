// src: disasm client.dll:0x3027b0..0x302878 (200 B, 5-chunk CHAININFO)
//      schema (work/schemas/client.dll.json CNetworkedIKContext sizeof 0x50, m_ProceduralTargetContexts at +0x08)
//      CUtlVector<T>::RemoveMultiple(int elem, int num) for an 0x50-byte polymorphic element (virtual dtor slot 0).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

class CNetworkedIKContext { // src: schema client.dll.json (size 80)
public:
    virtual ~CNetworkedIKContext();

    uint64_t m_ProceduralTargetContexts[9]; // +0x08..+0x50
};
static_assert(sizeof(CNetworkedIKContext) == 0x50, "CNetworkedIKContext size");

// client.dll:0x3027b0 (200 B, 5ch)
template void CUtlVector<CNetworkedIKContext>::RemoveMultiple(int elem, int num);
