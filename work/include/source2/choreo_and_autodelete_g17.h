#pragma once
// src: disasm server.dll / client.dll CChoreoChannel::RemoveEvent & CUtlVectorAutoPurge dtor:
//      0xb06260/0xa3a820 (198 B x2, ch=5, 10 rows),
//      0x1dd770/0x6a8aa0 (253 B x2, ch=5, 10 rows);
//      reuses frozen tier1/utlvector.h & utlbuffer_char_ops_g17.h read-only.
// Canonical Source 2 choreo channel event removal & auto-delete vector destructor header.

#include <stddef.h>
#include <stdint.h>

#include "source2/utlbuffer_char_ops_g17.h"

class IChoreoChannelEvent {
public:
    virtual ~IChoreoChannelEvent();
    virtual int32_t GetType() const;
    virtual const char* GetName() const;
    virtual void Destroy(int32_t nFlags); // slot 3 (+0x18)
};

class CChoreoChannelEventList {
public:
    virtual ~CChoreoChannelEventList();

    void RemoveEvent(IChoreoChannelEvent* pEvent);

    CUtlVector<IChoreoChannelEvent*> m_Events; // +0x08
};
static_assert(offsetof(CChoreoChannelEventList, m_Events) == 0x08, "CChoreoChannelEventList::m_Events offset");

// guess: element name (16 bytes, out-of-line destructor); held by pointer in a CUtlVectorAutoPurge
//        (server.dll 0x1dd770 / client.dll 0x6a8aa0, instantiated in work/src/tus/choreo_and_autodelete_g17.cpp)
struct SharedOwnedPair16_t {
    uint64_t m_nId;
    void* m_pOwner;

    ~SharedOwnedPair16_t();
};
static_assert(sizeof(SharedOwnedPair16_t) == 0x10, "SharedOwnedPair16_t size");
