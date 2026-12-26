// src: RTTI CDAC_Ability_Lich_ChainFrost, server.dll vtable slot 245; list names from 0x0d2670_CDAC_Ability_Spawn.cpp
#include "include/dac_modifier_events.h"
#include "include/dac_ability_move_parent.h"
#include "source2/shared_exact_utils_g16.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_Lich_ChainFrost : public CDAC_Ability {
public:
    void OnSpellStart() override;

    uint64_t m_SoundEventGuid; // +0x538
    CUtlVector<int32_t> m_vecUnk540; // +0x540 not read here
    CUtlVector<int32_t> m_vecJumps; // +0x558 "jumps"
    CUtlVector<int32_t> m_vecUnk570; // +0x570 not read here
    CUtlVector<int32_t> m_vecUnk588; // +0x588 not read here
    CUtlVector<float> m_vecUnk5a0; // +0x5a0 not read here
    int32_t m_nJumpsLeft; // +0x5b8 "jumps" of the running cast guess: name
};
static_assert(offsetof(CDAC_Ability_Lich_ChainFrost, m_vecUnk5a0) == 0x5a0, "m_vecUnk5a0");

// server.dll:0xfee90 (1,091 B)
void CDAC_Ability_Lich_ChainFrost::OnSpellStart()
{
    if (!ToDACNPC(EntityFromHandle(m_hCastTarget)))
        return;
    m_nJumpsLeft = GetLevelSpecialValue(m_vecJumps, m_iLevel);
    KeyValues kv("modifier_lich_chain_frost");
    kv.SetPtr("target", ToDACNPC(EntityFromHandle(m_hCastTarget)));
    kv.SetFloat("delay", 0.0f);
    kv.SetInt("jumps", m_nJumpsLeft);
    Vector vecPosition = UnitOrigin(GetAbilityMoveParent(this));
    kv.SetString("position", SharedVarArgs("%f %f %f", vecPosition.x, vecPosition.y, vecPosition.z));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_lich_chain_frost", &kv, false);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Lich.ChainFrost", nullptr, false);
}
