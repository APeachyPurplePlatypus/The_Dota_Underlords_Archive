#pragma once
// src: RTTI (.?AVCImpactEffectsManager@@ in client.dll:0x850a00)
// Canonical Source 2 CImpactEffectsManager header (reads tier0_memalloc.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "tier0_memalloc.h"
#include "impact_effects_list.h"
#include "interfaces/iresourcesystem.h"

class ISurfacePropsRegistry;

// src: RTTI (.?AVCImpactEffectsList@@ vtable client.dll:0xe84068, sizeof 0x40)
class CImpactEffectsList : public CSurfacePropReloadableDataTable<CImpactEffectElement> {
public:
    CImpactEffectsList(); // src: client.dll:0x84fe70
    ~CImpactEffectsList() {
        if (m_hManifest) {
            g_pResourceSystem->DestroyResourceManifest(m_hManifest);
            m_hManifest = nullptr;
        }
    }

    void LoadFromFile(ISurfacePropsRegistry* pRegistry); // src: client.dll:0x850090
    void PrepareSurface(int nIdx, int nBaseIdx) override;
    void ApplySurfaceKV3(int nIdx, KeyValues3* pKV) override;

    HResourceManifest m_hManifest; // +0x38
};
static_assert(offsetof(CImpactEffectsList, m_hManifest) == 0x38, "CImpactEffectsList::m_hManifest");
static_assert(sizeof(CImpactEffectsList) == 0x40, "CImpactEffectsList size");

using CImpactEffectsData = CImpactEffectsList;

class CImpactEffectsManager {
public:
    uint8_t m_Opaque00[0x10];         // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque base prefix before m_pData (+0x10)
    CImpactEffectsList* m_pData;      // +0x10

    bool Init();     // src: client.dll:0x850a00
    void Shutdown(); // src: client.dll:0x850a50
};
static_assert(offsetof(CImpactEffectsManager, m_pData) == 0x10, "CImpactEffectsManager::m_pData");
