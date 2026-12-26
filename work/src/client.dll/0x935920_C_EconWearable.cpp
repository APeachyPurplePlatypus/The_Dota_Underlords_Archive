// src: RTTI .?AVC_EconWearable@@ (client.dll vtable 0xeb9518)
//   RefreshParticleSystems (0x935920, 133 B; slot 276), Equip (0x935d20, 203 B; slot 292),
//   GetLoadoutSlot (0x9361d0, 172 B; slot 299). guess: the three names.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w193_entity_lookup.h"
#include "../../include/source2/client_dac_wearable.h"
#include "../../include/source2/econ_item_view_styles.h"

constexpr float CLIENT_THINK_ALWAYS = -1293.0f; // Source SDK iclientthinkable.h

// client.dll:0x935920 (133 B)
void C_EconWearable::RefreshParticleSystems() {
    if (m_bParticleSystemsCreated) {
        int32_t nDisableMode = m_nDisableMode;
        m_nDisableMode = 1;
        IsWearableRenderHidden();
        m_nDisableMode = nDisableMode;
        IsWearableRenderHidden();
    }
    if (IsEntityInterpolating()) {
        g_DacWearableThinkList.SetNextClientThink(GetEntityHandle(), 0, &DacWearable_ClientThinkThunk, CLIENT_THINK_ALWAYS);
    }
}

// client.dll:0x935d20 (203 B)
void C_EconWearable::Equip() {
    C_BaseEntity* pOwner = GameEntityFromHandle(m_hOwnerEntity);
    BaseReleaseModel();
    m_nWearableState = 0;
    SetupItemAttributes();
    ReapplyProvision();
    if (pOwner) {
        FollowOwner(pOwner);
        ChangeTeam(pOwner->m_iTeamNum);
    }
}

// client.dll:0x9361d0 (172 B)
int32_t C_EconWearable::GetLoadoutSlot() {
    CAttributeContainer* pContainer = reinterpret_cast<CAttributeContainer*>(GetAttributeContainer());
    CEconItemView* pItem = pContainer ? reinterpret_cast<CEconItemView*>(&pContainer->m_Item) : nullptr;
    if (pItem) {
        return pItem->GetStaticData() ? pItem->GetStaticData()->GetDefaultLoadoutSlot() : 0;
    }
    return 0;
}
