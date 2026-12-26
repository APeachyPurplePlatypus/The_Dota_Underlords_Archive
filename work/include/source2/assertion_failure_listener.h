#pragma once
// src: RTTI (.?AVIAssertionFailureListener@@);
//      imp:tier0.dll!UnregisterAssertionFailureListener;
//      disasm server.dll:0x1a2d60 (70 B, sizeof 0x18), client.dll:0x6994a0 (70 B).
// Source 2 IAssertionFailureListener shared header.

#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) void UnregisterAssertionFailureListener(void* pListener);

class IAssertionFailureListener {
public:
    void* m_pOwnerContext;    // +0x08
    bool m_bRegistered;       // +0x10
    uint8_t m_AlignTail[7];   // RULE-EXCEPTION: filler-member, alignment padding (sizeof 0x18)

    IAssertionFailureListener();
    virtual ~IAssertionFailureListener() {
        if (m_bRegistered) {
            UnregisterAssertionFailureListener(this);
        }
    }
};
static_assert(offsetof(IAssertionFailureListener, m_bRegistered) == 0x10, "IAssertionFailureListener::m_bRegistered");
static_assert(sizeof(IAssertionFailureListener) == 0x18, "IAssertionFailureListener size");
