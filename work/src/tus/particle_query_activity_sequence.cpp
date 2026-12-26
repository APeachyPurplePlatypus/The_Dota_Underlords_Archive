// src: RTTI .?AVCParticleSystemQuery@@, slot 17 (server.dll:0x89e100, client.dll:0x86ec00)
#include "source2/client_particlequery.h"
#include "source2/resource_strong_handle.h"
#include "source2/studio_animation.h"

// guess: name. The data of a model that is referenced and loaded.
static inline CStudioHdr* GetReferencedModel(ResourceHandle_t const& hModel) {
    if (!hModel || hModel->m_nRefCount <= 0) {
        return nullptr;
    }
    return static_cast<CStudioHdr*>(hModel->m_pData);
}

// The sequence of the activity that fits the activity modifier "particle" best; no sequence without the model.
HSequence CParticleSystemQuery::SelectActivitySequence(const ResourceHandle_t& hModel, const char* pszActivity) {
    CStudioHdr* pModel = GetReferencedModel(hModel);
    if (!pModel) {
        return HSequence(-1);
    }

    int nActivity = LookupActivity(pModel, pszActivity);
    static CUtlSymbol s_ParticleModifier = FindOrAddActivityModifier("particle");
    return SelectWeightedSequenceFromModifiers(pModel, nActivity, &s_ParticleModifier, 1);
}
