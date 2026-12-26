// src: RTTI C_DAC_Wearable, slot 10. src: guess - UpdateOnRemove releases
// combiner state, the viewmodel attachment and the eye occlusion scene object.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_dac_wearable.h"
#include "source2/client_generic_flex_cycler.h"
#include "include/w193_entity_lookup.h"

void operator delete(void* pMem, size_t nSize) noexcept; // client.dll:0xacbeb0

void C_DAC_Wearable::UpdateOnRemove()
{
    if (m_pMaterialOverrides) {
        delete m_pMaterialOverrides;
        m_pMaterialOverrides = nullptr;
    }
    if (WearableMaterialParams* pParams = m_pMaterialParams) {
        DestructWearableMaterialParams(pParams);
        // Sized delete at 0x631e26 gives the allocation size of this opaque type.
        ::operator delete(pParams, 0x3a0);
        m_pMaterialParams = nullptr;
    }

    if (EntityFromHandle(m_hOwnerEntity))
        m_hOwnerEntity.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
    ReapplyProvision();

    if (EntityListIdentity(g_pEntityList, m_hViewmodelAttachment))
        UTIL_Remove(EntityFromHandle(m_hViewmodelAttachment));
    ResetWearableEffect(0, false);

    if (m_pEyeOcclusionSceneObject) {
        g_pSceneSystem->DeleteSceneObject(m_pEyeOcclusionSceneObject);
        m_pEyeOcclusionSceneObject = nullptr;
    }
    BaseUpdateOnRemove();
}
