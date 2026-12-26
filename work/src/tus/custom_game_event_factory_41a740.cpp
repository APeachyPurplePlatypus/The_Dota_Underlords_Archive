// src: RTTI (.?AVCClientMsg_CustomGameEvent@@,
//            .?AV?$CBaseCmdKeyValues@VCClientMsg_CustomGameEvent@@@@);
//      server.dll:0x41a740 (4x 140 B = 560 B).

#include <stddef.h>
#include <stdint.h>
#include <new>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/tier0_memalloc.h"

#include <string.h>

struct ProtobufHasBits1 {
    uint32_t m_Bits[1];
    ProtobufHasBits1() { memset(m_Bits, 0, sizeof(m_Bits)); }
};

struct InternalMetadataWithArena {
    void* m_pPtr;
    InternalMetadataWithArena() : m_pPtr(nullptr) {}
};

class CClientMsg_CustomGameEvent {
public:
    virtual ~CClientMsg_CustomGameEvent() {}

    static void SharedCtor(); // src: server.dll:0x480090

    CClientMsg_CustomGameEvent() : m_HasBits() {
        if (this != &g_DefaultInstance) {
            SharedCtor();
        }
        m_nCachedSize = 0;
        m_pName = &g_DefaultEmptyString;
        m_pData = &g_DefaultEmptyString;
    }

    InternalMetadataWithArena m_InternalMetadata; // +0x08
    ProtobufHasBits1 m_HasBits;                   // +0x10
    uint32_t m_nCachedSize;     // +0x14
    void* m_pName;              // +0x18
    void* m_pData;              // +0x20

    static char g_DefaultEmptyString; // src: server.dll:0x124e508
    static CClientMsg_CustomGameEvent g_DefaultInstance; // src: server.dll:0x125fa58
};
static_assert(sizeof(CClientMsg_CustomGameEvent) == 0x28, "CClientMsg_CustomGameEvent size");

template <class T>
class CBaseCmdKeyValues : public T {
public:
    void SetKeyValues(void* pKV); // src: server.dll:0x4105f0

    CBaseCmdKeyValues() : m_pKeyValues(nullptr) {
        SetKeyValues(nullptr);
    }

    void* m_pKeyValues; // +0x28
};
static_assert(sizeof(CBaseCmdKeyValues<CClientMsg_CustomGameEvent>) == 0x30, "CBaseCmdKeyValues size");

CBaseCmdKeyValues<CClientMsg_CustomGameEvent>* CreateCustomGameEventMsg41A740() {
    void* pMem = g_pMemAlloc->Alloc(sizeof(CBaseCmdKeyValues<CClientMsg_CustomGameEvent>));
    return pMem ? ::new (pMem) CBaseCmdKeyValues<CClientMsg_CustomGameEvent>() : nullptr;
}
