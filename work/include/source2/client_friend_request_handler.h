#pragma once
// src: RTTI (.?AVCFriendRequestHandler@@ in client.dll:0x1806d0)
// Canonical Source 2 CFriendRequestHandler header (reads tier1_containers.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "tier0_memalloc.h"

struct CFriendUtlString {
    char* m_pString; // +0x00

    void Purge(); // src: client.dll:0xaf4d00
    ~CFriendUtlString() {
        if (m_pString) {
            Purge();
        }
    }
};
static_assert(sizeof(CFriendUtlString) == 0x08, "CFriendUtlString size");

struct CFriendListenerEntry {
    uint64_t m_ulKey;  // +0x00
    void* m_pHandler;  // +0x08
};
static_assert(sizeof(CFriendListenerEntry) == 0x10, "CFriendListenerEntry size");

struct CFriendListenerVector {
    int32_t m_Size;                   // +0x00
    int32_t m_nAlign04;               // +0x04
    CFriendListenerEntry* m_pMemory;  // +0x08
};

extern CFriendListenerVector g_FriendGCListeners; // src: client.dll:0x10c9f20

struct CFriendRequestSub18 {
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque friend request callback state (sizeof 0x10)

    void Reset(); // src: client.dll:0x940c20
    ~CFriendRequestSub18() { Reset(); }
};
static_assert(sizeof(CFriendRequestSub18) == 0x10, "CFriendRequestSub18 size");

class CFriendRequestHandler {
public:
    CFriendUtlString m_strA;     // +0x08
    CFriendUtlString m_strB;     // +0x10
    CFriendRequestSub18 m_Sub18; // +0x18..+0x28

    virtual ~CFriendRequestHandler(); // src: client.dll:0x1806d0
};
static_assert(offsetof(CFriendRequestHandler, m_strA) == 0x08, "CFriendRequestHandler::m_strA");
static_assert(offsetof(CFriendRequestHandler, m_strB) == 0x10, "CFriendRequestHandler::m_strB");
static_assert(offsetof(CFriendRequestHandler, m_Sub18) == 0x18, "CFriendRequestHandler::m_Sub18");
static_assert(sizeof(CFriendRequestHandler) == 0x28, "CFriendRequestHandler size");
