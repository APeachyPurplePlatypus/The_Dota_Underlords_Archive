#define SOURCE2_NO_GLOBAL_NEW
#define CLIENT_DLL
#include "source2/econ_item_description.h"
#include "source2/tier0/vprof.h"
#include "source2/econ_schema_map_elements.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*);

// src: guess - name lookup expanded in client.dll:0x8e9efb.
inline const attachedparticlesystem_t* CEconItemSchema::GetAttributeControlledParticleSystemByName(const char* pszName) const {
    FOR_EACH_MAP_FAST(m_mapParticleSystems, i) {
        if (V_stricmp_fast(m_mapParticleSystems[i].pszSystemName ? m_mapParticleSystems[i].pszSystemName : "", pszName) == 0)
            return &m_mapParticleSystems[i];
    }
    return nullptr;
}


// src: str "CEconItemDescription::Generate_QualityDesc()" at client.dll:0xeb0a50
void CEconItemDescription::Generate_QualityDesc(const CLocalizationProvider* pLocalizationProvider,
                                               const IEconItemInterface* pEconItem) {
    VPROF_BUDGET("CEconItemDescription::Generate_QualityDesc()", "Econ Description");

    enum { AE_COMMUNITY = 5, AE_SELFMADE = 7 };
    const char* pszDescription;
    switch (pEconItem->GetQuality()) {
    case AE_COMMUNITY:
        pszDescription = "Attrib_Community_Description";
        break;
    case AE_SELFMADE:
        pszDescription = "Attrib_Selfmade_Description";
        break;
    default:
        return;
    }

    static CSchemaAttributeDefHandle pAttachParticleEffect("attach particle effect");
    static const attachedparticlesystem_t* pCommunitySparkle =
        GetItemSchema()->GetAttributeControlledParticleSystemByName("community_sparkle");

    if (pAttachParticleEffect && pCommunitySparkle && !FindAttribute(pEconItem, pAttachParticleEffect)) {
        AddAttributeDescription(pLocalizationProvider, pAttachParticleEffect, pCommunitySparkle->iCustomType, NUM_ATTRIB_COLORS);
    }
    LocalizedAddDescLine(pLocalizationProvider, pszDescription, ATTRIB_COL_NEUTRAL, kDescLineFlag_Misc,
                         nullptr, g_unDefaultDescSortKey);
}
