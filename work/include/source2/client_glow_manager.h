#pragma once
// src: RTTI (.?AVCGlowManager@@ in client.dll:0x2a61b0)
// Canonical Source 2 CGlowManager header (reads gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"

class CGlowManager {
public:
    virtual ~CGlowManager() {}
    uint8_t m_Opaque08[0x10];                  // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque glow manager prefix before m_vecGlowObjects (+0x18)
    CUtlVectorMemAlloc<void*> m_vecGlowObjects; // +0x18..+0x30

    void Shutdown(); // src: client.dll:0x2a61b0
};
static_assert(offsetof(CGlowManager, m_vecGlowObjects) == 0x18, "m_vecGlowObjects");
