// src: RTTI (.?AVCDACRichPresence@@)
// client.dll:0x6c6490 (383 B, build 552)

#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"

extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(void* pCallback);

struct CUtlStringRP {
    char* m_pString;

    ~CUtlStringRP() {
        if (m_pString) {
            Purge();
        }
    }

    void Purge(); // src: client.dll:0xaf4d00
};
static_assert(sizeof(CUtlStringRP) == 0x08, "CUtlStringRP size");

struct CGameEventManagerRP {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void RemoveListener(void* pListener); // slot 5 (+0x28)
};

extern CGameEventManagerRP* g_pGameEventManagerRP; // src: client.dll:0x118d6a0

class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint64_t m_nSystemState08; // +0x08 // RULE-EXCEPTION: filler-member, opaque IGameSystem base state before CGameEventListener (+0x10)
};

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class CGameEventListener : public IGameEventListener2 {
public:
    bool m_bRegisteredForEvents; // +0x08 (within subobject; +0x18 in derived)

    virtual ~CGameEventListener() {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManagerRP) {
                g_pGameEventManagerRP->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }
};
static_assert(sizeof(CGameEventListener) == 0x10, "CGameEventListener size");

template <int32_t N>
class CCallbackImpl {
public:
    uint8_t m_nCallbackFlags; // +0x08
    int32_t m_iCallback;      // +0x0c

    virtual ~CCallbackImpl() {
        if (m_nCallbackFlags & 1) {
            SteamAPI_UnregisterCallback(this);
        }
    }
};

struct RichPresenceSubObj {
    uint8_t m_Opaque[0x30]; // +0x00..+0x30 // RULE-EXCEPTION: filler-member, opaque subobject destroyed by 0x123b40
    ~RichPresenceSubObj(); // src: client.dll:0x123b40
};
static_assert(sizeof(RichPresenceSubObj) == 0x30, "RichPresenceSubObj size");

struct RichPresenceEntry {
    int32_t m_nHash;   // +0x00
    int32_t m_nKey;    // +0x04
    int32_t m_nValue;  // +0x08
};
static_assert(sizeof(RichPresenceEntry) == 0x0c, "RichPresenceEntry size");

struct CUtlHashTableRP {
    RichPresenceEntry* m_pMemory; // +0x00
    int32_t m_nAllocationCount;   // +0x08
    int32_t m_nGrowSize;          // +0x0c
    int32_t m_nCount;             // +0x10

    ~CUtlHashTableRP() {
        if (m_nCount != 0) {
            int32_t nRemaining = m_nCount;
            RichPresenceEntry* pMem = m_pMemory;
            for (int32_t i = m_nAllocationCount - 1; i >= 0; --i) {
                if (pMem[i].m_nHash >= 0) {
                    pMem[i].m_nHash = static_cast<int32_t>(0x80000000u);
                    if (--nRemaining == 0) {
                        break;
                    }
                }
            }
            m_nCount = 0;
        }
        if ((m_nGrowSize & 0xc0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

class CDACRichPresence : public IGameSystem, public CGameEventListener {
public:
    uint64_t m_nGap20;             // +0x20
    CUtlStringRP m_Str28;          // +0x28
    CUtlStringRP m_Strings[5];     // +0x30..+0x58
    uint64_t m_nGap58[2];          // +0x58..+0x68 // RULE-EXCEPTION: filler-member, opaque gap before subobject +0x68
    RichPresenceSubObj m_Sub68;    // +0x68..+0x98
    CUtlHashTableRP m_Table98;     // +0x98..+0xb0
    uint64_t m_nGapB0[5];          // +0xb0..+0xd8 // RULE-EXCEPTION: filler-member, opaque gap before callback +0xd8
    CCallbackImpl<16> m_Callback1; // +0xd8..+0xe8
    uint64_t m_nGapE8[3];          // +0xe8..+0x100 // RULE-EXCEPTION: filler-member, opaque gap before callback +0x100
    CCallbackImpl<12> m_Callback2; // +0x100..+0x110

    ~CDACRichPresence();
};
static_assert(offsetof(CDACRichPresence, m_Str28) == 0x28, "m_Str28");
static_assert(offsetof(CDACRichPresence, m_Strings) == 0x30, "m_Strings");
static_assert(offsetof(CDACRichPresence, m_Sub68) == 0x68, "m_Sub68");
static_assert(offsetof(CDACRichPresence, m_Table98) == 0x98, "m_Table98");
static_assert(offsetof(CDACRichPresence, m_Callback1) == 0xd8, "m_Callback1");
static_assert(offsetof(CDACRichPresence, m_Callback2) == 0x100, "m_Callback2");

CDACRichPresence::~CDACRichPresence() {
}
