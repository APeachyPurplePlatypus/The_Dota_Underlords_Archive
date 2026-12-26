// src: RTTI C_DAC_NPC, slot 10. src: guess - UpdateOnRemove releases
// particle effects and disposes of the NPC's wearables before base cleanup.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_dac_npc.h"
#include "source2/client_think_list.h"
#include "source2/client_dac_wearable.h"
#include "source2/client_dac_map_prop.h"
#include "source2/client_game_particle_manager.h"
#include "include/w193_entity_lookup.h"

void operator delete(void* pMem, size_t nSize) noexcept; // client.dll:0xacbeb0
extern CGameParticleManagerSystem g_GameParticleManagerSystem; // client.dll:0x10b2e78

// src: guess - the attachment lookup also used at client.dll:0x622c40.
// The caller already excluded INVALID_EHANDLE_INDEX.
static CEntityIdentity* ValidAttachmentIdentity(const CBaseHandle& handle)
{
    if (handle.m_Index == 0xfffffffeu)
        return nullptr;
    int index = EntitySystemEntryIndex(handle);
    auto* chunk = g_pEntityList->m_pChunks[index / 512];
    if (!chunk)
        return nullptr;
    auto* identity = &chunk[index % 512];
    if (!identity || identity->m_EHandle != handle.m_Index)
        return nullptr;
    return identity;
}

static C_BaseAnimating* ResolveValidAttachment(const CBaseHandle& handle)
{
    auto* identity = ValidAttachmentIdentity(handle);
    return identity ? reinterpret_cast<C_BaseAnimating*>(identity->m_pInstance) : nullptr;
}

void C_DAC_NPC::UpdateOnRemove()
{
    if (WearableMaterialParams* pParams = m_pMaterialParams) {
        DestructWearableMaterialParams(pParams);
        ::operator delete(pParams, 0x3a0);
        m_pMaterialParams = nullptr;
    }
    if (m_EffectC00.m_pOwner) {
        DacMapProp_StopParticle(m_EffectC00.m_pOwner, false, true, true, true);
        m_EffectC00.Reset();
    }
    if (m_EffectC38.m_pOwner) {
        DacMapProp_StopParticle(m_EffectC38.m_pOwner, false, true, true, true);
        m_EffectC38.Reset();
    }
    if (m_pCosmeticParticleEffect.m_pOwner) {
        DacMapProp_StopParticle(m_pCosmeticParticleEffect.m_pOwner, false, true, true, true);
        m_pCosmeticParticleEffect.Reset();
    }
    for (const auto& effect : m_vecParticleEffects) {
        if (auto* pManager = g_GameParticleManagerSystem.m_pParticleManager)
            pManager->DestroyParticle(effect.m_nParticleIndex, false);
    }
    m_vecParticleEffects.RemoveAll();

    for (auto attachment : m_vecAttachmentEntities) {
        if (!attachment.IsValid())
            continue;
        auto* pWearable = static_cast<C_DAC_Wearable*>(ResolveValidAttachment(attachment));
        if (pWearable->m_pMaterialOverrides) {
            delete pWearable->m_pMaterialOverrides;
            pWearable->m_pMaterialOverrides = nullptr;
        }
        pWearable->ResetWearableEffect(0, true);
        g_ClientThinkList.SetNextClientThink(pWearable->GetEntityHandle(), CUtlStringToken{}, &DacWearable_ClientThinkThunk, -1.0f);
        UTIL_Remove(pWearable);
    }
    if (m_hatProp.IsValid()) {
        UTIL_Remove(ResolveValidAttachment(m_hatProp));
        m_hatProp.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
    }
    m_vecAttachmentEntities.Purge();
    BaseUpdateOnRemove();
}
