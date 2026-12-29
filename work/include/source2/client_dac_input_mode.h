#pragma once
// src: RTTI .?AVCDACInputMode_Default@@ (vtable client.dll:0xe2e610, 8 slots). The input mode that drags units and items;
//      the member functions below are called from slots 3 (0x65aba0), 4 (0x6598a0) and 5 (0x65b6f0).

#include "client_dac_map_prop.h"
#include "client_dac_npc.h"
#include "mathlib_types.h"
#include "../../src/client.dll/include/utlblockmemory.h"

extern float GetBenchScale(); // src: client.dll:0x6c9410; guess: name

// guess: name; the effect handles of a set of effects that end together
struct CDacWpParticleLinkVector : public CUtlVector<CDacWpParticleLink, CUtlBlockMemory<CDacWpParticleLink, int> > {
    void ResetAll(); // src: client.dll:0x633aa0; guess: name
};
static_assert(sizeof(CDacWpParticleLinkVector) == 0x18, "CDacWpParticleLinkVector size");

class CDACInputMode_Default {
public:
    virtual void v00();
    virtual void StartUnitDrag(C_DAC_NPC* pUnit); // slot 1, client.dll:0x657c60
    virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();

    // guess: names
    void StopDragEffects();  // src: client.dll:0x659050
    void EndDrag();          // src: client.dll:0x6591c0
    void StopRangeEffects(); // src: client.dll:0x658490

    bool m_bActive;                         // +0x08 guess: name
    int32_t m_nDragStartMouseX;             // +0x0c guess: name
    int32_t m_nDragStartMouseY;             // +0x10 guess: name
    int32_t m_nUnk14;                       // +0x14
    int32_t m_nDragStartCellX;              // +0x18 guess: name
    int32_t m_nDragStartCellY;              // +0x1c guess: name
    bool m_bDragMoved;                      // +0x20 guess: name
    bool m_bUnk21;                          // +0x21
    bool m_bDragFromShop;                   // +0x22 guess: name
    bool m_bDraggingUnit;                   // +0x23 guess: name
    int32_t m_nDraggedUnitServerEntIndex;   // +0x24 guess: name
    CBaseHandle m_hDraggedUnit;             // +0x28 guess: name
    Vector2D m_vecDragOffset;               // +0x2c guess: name
    int32_t m_nUnk34;                       // +0x34
    C_DAC_NPC* m_pDraggedUnit;              // +0x38 guess: name
    CDacWpParticleLink m_hEffect40;         // +0x40
    CDacWpParticleLink m_hEffect60;         // +0x60
    CDacWpParticleLink m_hEffect80;         // +0x80
    CDacWpParticleLink m_hEffectA0;         // +0xa0
    uint8_t m_Opaquec0[0x18];               // +0xc0..+0xd8 // RULE-EXCEPTION: filler-member, not read by the recorded functions
    CDacWpParticleLinkVector m_vecEffectsD8; // +0xd8
};
static_assert(offsetof(CDACInputMode_Default, m_pDraggedUnit) == 0x38, "CDACInputMode_Default::m_pDraggedUnit");
static_assert(offsetof(CDACInputMode_Default, m_hEffect60) == 0x60, "CDACInputMode_Default::m_hEffect60");
static_assert(offsetof(CDACInputMode_Default, m_vecEffectsD8) == 0xd8, "CDACInputMode_Default::m_vecEffectsD8");
