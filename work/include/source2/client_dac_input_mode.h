#pragma once
// src: RTTI .?AVCDACInputMode_Default@@ (vtable client.dll:0xe2e610, 8 slots). The input mode that drags units and items;
//      the member functions below are called from slots 3 (0x65aba0), 4 (0x6598a0) and 5 (0x65b6f0).

#include "client_dac_map_prop.h"
#include "client_dac_npc.h"
#include "../../src/client.dll/include/utlblockmemory.h"

// guess: name; the effect handles of a set of effects that end together
struct CDacWpParticleLinkVector : public CUtlVector<CDacWpParticleLink, CUtlBlockMemory<CDacWpParticleLink, int> > {
    void ResetAll(); // src: client.dll:0x633aa0; guess: name
};
static_assert(sizeof(CDacWpParticleLinkVector) == 0x18, "CDacWpParticleLinkVector size");

class CDACInputMode_Default {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();

    // guess: names
    void StopDragEffects();  // src: client.dll:0x659050
    void EndDrag();          // src: client.dll:0x6591c0
    void StopRangeEffects(); // src: client.dll:0x658490

    bool m_bActive;                         // +0x08 guess: name
    uint8_t m_Opaque09[0x2f];               // +0x09..+0x38 // RULE-EXCEPTION: filler-member, not read by the recorded functions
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
