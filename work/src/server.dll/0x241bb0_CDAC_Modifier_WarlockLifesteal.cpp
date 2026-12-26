// src: RTTI CDAC_Modifier_WarlockLifesteal, str "modifier_warlock_lifesteal_aura".
// server.dll:0x241bb0 (533 B), vtable 0xd532b0 slot 68
#include "source2/dac_npc_modifiers.h"

// src: guess - resolve a modifier handle through the entity list, rejecting both sentinel values.
static CBaseEntity* EntityFromHandle(const CBaseHandle& handle)
{
    if (!handle.IsValid() || handle.m_Index == 0xfffffffeu)
        return nullptr;
    int entry = handle.IsValid() ? handle.GetEntryIndex() : CBaseHandle::ENT_ENTRY_MASK;
    CEntityIdentity* chunk = g_pEntityList->m_pChunks[entry / 512];
    CEntityIdentity* identity = chunk ? &chunk[entry % 512] : nullptr;
    if (!identity || identity->m_EHandle != handle.m_Index)
        return nullptr;
    return identity->m_pInstance;
}

// src: guess - only DAC NPCs can receive the aura.
static CDAC_NPC* GetModifierParent(const CDAC_Modifier* modifier)
{
    CBaseEntity* parent = EntityFromHandle(modifier->m_hParent);
    if (!parent)
        return nullptr;
    if (parent->m_bIsDACNPC)
        return static_cast<CDAC_NPC*>(parent);
    return nullptr;
}

class CDAC_Modifier_WarlockLifesteal : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    CDAC_Modifier* m_pLifestealAura; // src: guess - modifier returned by AddNewModifier
};

static_assert(offsetof(CDAC_Modifier_WarlockLifesteal, m_pLifestealAura) == 0x840, "aura offset");

void CDAC_Modifier_WarlockLifesteal::OnCreated(KeyValues* pKV)
{
    CBaseEntity* pEntity = EntityFromHandle(m_hAbility);
    CDAC_Ability* pAbility = pEntity ? dynamic_cast<CDAC_Ability*>(pEntity) : nullptr;
    m_pLifestealAura = GetModifierParent(this)->AddNewModifier(
        GetModifierParent(this), pAbility, "modifier_warlock_lifesteal_aura", pKV, false);
}
