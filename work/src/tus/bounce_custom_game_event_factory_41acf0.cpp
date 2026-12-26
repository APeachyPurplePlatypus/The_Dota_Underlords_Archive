// src: RTTI (.?AVCClientMsg_CustomGameEventBounce@@,
//            .?AV?$CBaseCmdKeyValues@VCClientMsg_CustomGameEventBounce@@@@);
//      server.dll:0x41acf0 / client.dll:0x2f5590 (147 B each = 294 B).

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/tier0_memalloc.h"

struct BounceMsgHasBits1 {
    uint32_t m_Bits[1];
    BounceMsgHasBits1() { memset(m_Bits, 0, sizeof(m_Bits)); }
};

struct BounceMsgInternalMetadata {
    void* m_pPtr;
    BounceMsgInternalMetadata() : m_pPtr(nullptr) {}
};

class CClientMsg_CustomGameEventBounce {
public:
    virtual ~CClientMsg_CustomGameEventBounce() {}

    static void SharedCtor(); // src: server.dll:0x480150

    CClientMsg_CustomGameEventBounce() : m_HasBits() {
        if (this != &g_DefaultInstance) {
            SharedCtor();
        }
        m_nCachedSize = 0;
        m_pName = &g_DefaultEmptyString;
        m_pData = &g_DefaultEmptyString;
        m_nPlayerSlot = 0;
    }

    BounceMsgInternalMetadata m_InternalMetadata; // +0x08
    BounceMsgHasBits1 m_HasBits;                  // +0x10
    uint32_t m_nCachedSize;                       // +0x14
    void* m_pName;                                // +0x18
    void* m_pData;                                // +0x20
    uint32_t m_nPlayerSlot;                       // +0x28

    static char g_DefaultEmptyString;                          // src: server.dll:0x124e508
    static CClientMsg_CustomGameEventBounce g_DefaultInstance; // src: server.dll:0x125fb18
};
static_assert(sizeof(CClientMsg_CustomGameEventBounce) == 0x30, "CClientMsg_CustomGameEventBounce size");

template <class T>
class CBaseCmdKeyValues : public T {
public:
    void SetKeyValues(void* pKV); // src: server.dll:0x41d1d0

    CBaseCmdKeyValues() : m_pKeyValues(nullptr) {
        SetKeyValues(nullptr);
    }

    void* m_pKeyValues; // +0x30
};
static_assert(sizeof(CBaseCmdKeyValues<CClientMsg_CustomGameEventBounce>) == 0x38, "CBaseCmdKeyValues size");

CBaseCmdKeyValues<CClientMsg_CustomGameEventBounce>* CreateCustomGameEventBounceMsg41ACF0() {
    void* pMem = g_pMemAlloc->Alloc(sizeof(CBaseCmdKeyValues<CClientMsg_CustomGameEventBounce>));
    return pMem ? ::new (pMem) CBaseCmdKeyValues<CClientMsg_CustomGameEventBounce>() : nullptr;
}
