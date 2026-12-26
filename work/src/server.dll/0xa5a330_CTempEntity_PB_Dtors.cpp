// src: RTTI (.?AVCBaseTempEntity@@ and CMsgTEBeamEntPoint/CMsgTEBeamPoints/CMsgTEBSPDecal/CMsgTEPhysicsProp);
//      server.dll:0xa5a330, 0xa5b4d0, 0xa5cac0, 0xa65df0 and client.dll:0x8c7250, 0x8c74b0, 0x8c7d90, 0x8d0ea0 (206 B x 8).
// Reconstructed Source 2 CBaseTempEntity protobuf-backed subclass destructors (linked with /GL + --protobuf-obj te).

#include <stddef.h>
#include <stdint.h>
#include "te.pb.h"

struct CBaseTempEntityListenerList {
    void* m_pListHead;    // +0x00
    void* m_pMemory;      // +0x08
    uint64_t m_nAlloc;    // +0x10
    uint32_t m_nOwnerID;  // +0x18
    int32_t m_nDepth;     // +0x1c
    uint64_t m_nAux20;    // +0x20
    uint64_t m_nAux28;    // +0x28
    uint64_t m_nAux30;    // +0x30
    ~CBaseTempEntityListenerList(); // src: server.dll:0x0b46f0 (CUtlSlot::~CUtlSlot)
};
static_assert(sizeof(CBaseTempEntityListenerList) == 0x38, "CBaseTempEntityListenerList size");

class CBaseTempEntity {
public:
    virtual void Send();
    ~CBaseTempEntity() {}
    CBaseTempEntityListenerList m_Listeners; // +0x08..+0x40
    CBaseTempEntity* m_pNext;                // +0x40
};
static_assert(offsetof(CBaseTempEntity, m_pNext) == 0x40, "CBaseTempEntity::m_pNext offset");
static_assert(sizeof(CBaseTempEntity) == 0x48, "CBaseTempEntity size");

template <typename TMsg>
class CTempEntityMessage : public CBaseTempEntity {
public:
    TMsg m_Msg; // +0x48
};

// Implicitly-generated ~CTempEntityMessage<TMsg>() omits redundant derived vftable store when non-user-provided.
template <typename TMsg>
void DestroyTempEntityMessage(CTempEntityMessage<TMsg>* pObj) {
    pObj->~CTempEntityMessage<TMsg>();
}

template void DestroyTempEntityMessage<CMsgTEBeamEntPoint>(CTempEntityMessage<CMsgTEBeamEntPoint>*);
template void DestroyTempEntityMessage<CMsgTEBeamPoints>(CTempEntityMessage<CMsgTEBeamPoints>*);
template void DestroyTempEntityMessage<CMsgTEBSPDecal>(CTempEntityMessage<CMsgTEBSPDecal>*);
template void DestroyTempEntityMessage<CMsgTEPhysicsProp>(CTempEntityMessage<CMsgTEPhysicsProp>*);
