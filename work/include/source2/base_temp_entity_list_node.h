#pragma once

#include <stddef.h>
#include <stdint.h>

// src: str `"CBaseTempEntity::StaticInitTempEnts()"` (server.dll:0x768090/0x768020, client.dll:0x7780a0)
class CBaseTempEntityListNode {
public:
    // src: RTTI - CTEPhysicsProp slot 0 is the deleting destructor (server.dll:0xa65ec0).
    virtual ~CBaseTempEntityListNode();
    // src: guess - CTEBeamPoints slot 1 (server.dll:0xa5b450) forwards recipients.
    virtual void Dispatch(class IRecipientFilter* pFilter) = 0;
    virtual void Init();     // slot 2 (+0x10)
    virtual void Shutdown(); // slot 3 (+0x18)

    const char* m_pszName;
    void* m_pClassInfo;
    void* m_pSerializer;
    uint64_t m_nFlags;
    uint64_t m_nPriority;
    uint64_t m_nNetworkID;
    void* m_pOwner;
    CBaseTempEntityListNode* m_pNext; // +0x40
};
static_assert(offsetof(CBaseTempEntityListNode, m_pNext) == 0x40, "CBaseTempEntityListNode::m_pNext offset");
extern CBaseTempEntityListNode* g_pTempEntList;
