// src: RTTI CDAC_Modifier_Cinderwall_Aura (server.dll:0x3543a0, 573 B, str "modifier_barricade_aura");
//      same handle-lookup pattern as CDAC_Modifier_WarlockLifesteal (0x241bb0) and CDAC_Modifier_TrollASPD (0x2449a0).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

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

static CDAC_NPC* GetModifierParent(const CDAC_Modifier* modifier)
{
    CBaseEntity* parent = EntityFromHandle(modifier->m_hParent);
    if (!parent)
        return nullptr;
    if (parent->m_bIsDACNPC)
        return static_cast<CDAC_NPC*>(parent);
    return nullptr;
}

class CDAC_Modifier_Cinderwall_Aura : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // src: server.dll:0x3543a0 (573 B)

    int32_t m_nRange;       // +0x840 "range"
    float m_flFireDuration; // +0x844 "fire_duration"
};
static_assert(offsetof(CDAC_Modifier_Cinderwall_Aura, m_nRange) == 0x840, "CDAC_Modifier_Cinderwall_Aura::m_nRange offset");

void CDAC_Modifier_Cinderwall_Aura::OnCreated(KeyValues* pKV)
{
    m_nRange = pKV->GetInt("range");
    m_flFireDuration = pKV->GetFloat("fire_duration");
    CBaseEntity* pEntity = EntityFromHandle(m_hAbility);
    CDAC_Ability* pAbility = pEntity ? dynamic_cast<CDAC_Ability*>(pEntity) : nullptr;
    GetModifierParent(this)->AddNewModifier(
        GetModifierParent(this), pAbility, "modifier_barricade_aura", pKV, false);
}