#pragma once
// src: RTTI (.?AVCFriendRequestHandler@@ in client.dll:0x1806d0)
// Canonical Source 2 CFriendRequestHandler header (reads tier1_containers.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "tier0_memalloc.h"
#include "client_ui_close_popup.h"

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

class CFriendRequestHandler {
public:
    CFriendUtlString m_strA;     // +0x08
    CFriendUtlString m_strB;     // +0x10
    ScopedPopup_t m_Popup;       // +0x18 guess: name

    virtual ~CFriendRequestHandler(); // src: client.dll:0x1806d0
};
static_assert(offsetof(CFriendRequestHandler, m_strA) == 0x08, "CFriendRequestHandler::m_strA");
static_assert(offsetof(CFriendRequestHandler, m_strB) == 0x10, "CFriendRequestHandler::m_strB");
static_assert(offsetof(CFriendRequestHandler, m_Popup) == 0x18, "CFriendRequestHandler::m_Popup");
static_assert(sizeof(CFriendRequestHandler) == 0x28, "CFriendRequestHandler size");
