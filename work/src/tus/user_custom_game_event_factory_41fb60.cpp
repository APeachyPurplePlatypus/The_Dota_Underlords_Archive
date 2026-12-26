// src: RTTI (.?AVCUserMsg_CustomGameEvent@@,
//            .?AV?$CBaseCmdKeyValues@VCUserMsg_CustomGameEvent@@@@);
//      server.dll:0x41fb60 / client.dll:0x2f4ac0 (140 B x2 = 280 B).

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/tier0_memalloc.h"

struct UserMsgHasBits1 {
    uint32_t m_Bits[1];
    UserMsgHasBits1() { memset(m_Bits, 0, sizeof(m_Bits)); }
};

struct UserMsgInternalMetadata {
    void* m_pPtr;
    UserMsgInternalMetadata() : m_pPtr(nullptr) {}
};

class CUserMsg_CustomGameEvent {
public:
    virtual ~CUserMsg_CustomGameEvent() {}

    static void SharedCtor(); // src: server.dll:0x6b1330

    CUserMsg_CustomGameEvent() : m_HasBits() {
        if (this != &g_DefaultInstance) {
            SharedCtor();
        }
        m_nCachedSize = 0;
        m_pName = &g_DefaultEmptyString;
        m_pData = &g_DefaultEmptyString;
    }

    UserMsgInternalMetadata m_InternalMetadata; // +0x08
    UserMsgHasBits1 m_HasBits;                  // +0x10
    uint32_t m_nCachedSize;                     // +0x14
    void* m_pName;                              // +0x18
    void* m_pData;                              // +0x20

    static char g_DefaultEmptyString;                // src: server.dll:0x124e508
    static CUserMsg_CustomGameEvent g_DefaultInstance; // src: server.dll:0x126d900
};
static_assert(sizeof(CUserMsg_CustomGameEvent) == 0x28, "CUserMsg_CustomGameEvent size");

template <class T>
class CBaseCmdKeyValues : public T {
public:
    void SetKeyValues(void* pKV); // src: server.dll:0x4105f0

    CBaseCmdKeyValues() : m_pKeyValues(nullptr) {
        SetKeyValues(nullptr);
    }

    void* m_pKeyValues; // +0x28
};
static_assert(sizeof(CBaseCmdKeyValues<CUserMsg_CustomGameEvent>) == 0x30, "CBaseCmdKeyValues size");

CBaseCmdKeyValues<CUserMsg_CustomGameEvent>* CreateUserMsgCustomGameEvent41FB60() {
    void* pMem = g_pMemAlloc->Alloc(sizeof(CBaseCmdKeyValues<CUserMsg_CustomGameEvent>));
    return pMem ? ::new (pMem) CBaseCmdKeyValues<CUserMsg_CustomGameEvent>() : nullptr;
}
