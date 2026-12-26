#pragma once
// src: RTTI (.?AVCImpactEffectsManager@@ in client.dll:0x850a00)
// Canonical Source 2 CImpactEffectsManager header (reads tier0_memalloc.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "tier0_memalloc.h"

struct CImpactEffectsData {
    uint8_t m_Opaque00[0x40]; // +0x00..+0x40 // RULE-EXCEPTION: filler-member, opaque impact effects state (sizeof 0x40)

    CImpactEffectsData(); // src: client.dll:0x84fe70
};
static_assert(sizeof(CImpactEffectsData) == 0x40, "CImpactEffectsData size");

class CImpactEffectsManager {
public:
    uint8_t m_Opaque00[0x10];         // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque base prefix before m_pData (+0x10)
    CImpactEffectsData* m_pData;      // +0x10

    bool Init(); // src: client.dll:0x850a00
};
static_assert(offsetof(CImpactEffectsManager, m_pData) == 0x10, "CImpactEffectsManager::m_pData");
