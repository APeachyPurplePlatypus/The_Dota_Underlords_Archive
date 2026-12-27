#pragma once

#include "resource_strong_handle.h"
#include "surface_prop_data_table.h"

// src: RTTI CImpactEffectsList derives from CSurfacePropReloadableDataTable<CImpactEffectElement>.
// src: str client.dll:0x8502a0 reads "effect", "effect_alive", "effect_simplified",
// the four decal names and "use_oriented_effect" in each surface record.
class CImpactEffectElement {
public:
    ~CImpactEffectElement(); // client.dll:0x852d00

    CStrongHandle<InfoForResourceTypeIParticleSystemDefinition> m_Effect;
    CStrongHandle<InfoForResourceTypeIParticleSystemDefinition> m_EffectAlive;
    CStrongHandle<InfoForResourceTypeIParticleSystemDefinition> m_EffectSimplified;
    CUtlString m_ImpactDecalName;
    CUtlString m_ImpactGrazingDecalName;
    CUtlString m_SprayDecalName;
    CUtlString m_SprayDecalNameAlive;
    bool m_bUseOrientedEffect = false;
};

static_assert(sizeof(CImpactEffectElement) == 0x40, "impact effect stride");
static_assert(offsetof(CSurfacePropReloadableDataTable<CImpactEffectElement>, m_Data) == 0x20, "surface data");

extern template int CUtlVector<CImpactEffectElement>::InsertMultipleBefore(int, int); // client.dll:0x853a10
