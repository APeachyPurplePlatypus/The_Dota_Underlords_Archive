#pragma once
// src: RTTI (.?AVCNavPathCostCore@@ in server.dll);
//      disasm server.dll:0x9dea60 (43 B, ??_G, sizeof == 0x30, Track B legacy src=None rebind);
//      reads frozen source2/tier0_memalloc.h read-only.
// Canonical Source 2 CNavPathCostCore header (server.dll).

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/tier0_memalloc.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

class CPathCostBase {
public:
    virtual ~CPathCostBase() {} // src: server.dll:0x9dea60 (??_7CPathCostBase@@6B@ @ 0xfac828)

    void* m_pNavMesh;           // +0x08
    float m_flStepHeight;       // +0x10
    float m_flMaxJumpHeight;    // +0x14
    float m_flMaxDropHeight;    // +0x18
    float m_flCrouchHeight;     // +0x1c
    float m_flLadderCostScale;  // +0x20
    float m_flAvoidCostScale;   // +0x24
    uint32_t m_nHullFlags;      // +0x28
    uint32_t m_nPathFlags;      // +0x2c
};
static_assert(sizeof(CPathCostBase) == 0x30, "CPathCostBase size");

class CNavPathCostCore : public CPathCostBase {
public:
    CNavPathCostCore();
};
static_assert(sizeof(CNavPathCostCore) == 0x30, "CNavPathCostCore size");
