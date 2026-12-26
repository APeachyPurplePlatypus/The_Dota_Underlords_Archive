// src: RTTI CDAC_Modifier_MaelstromOld (server.dll:0x23a260, 3 chunks, 1481 B);
//      OnCreated server.dll:0x23a0e0 ("bolt_chance_percentage", "bolt_damage", "bolt_targets",
//      "bolt_search_radius", "chain_delay_time", "chain_cooldown");
//      str "modifier_maelstrom_chain", "modifier_maelstrom_chain_old", "target";
//      mac552 RollPseudoRandomPercentage (id 0x2f).
// Linked group with CUtlHashMap<int, float>::InsertUnconstructed (server.dll:0x2d95c0): the link removes its constant third parameter.
#define GAME_DLL
#include "../server.dll/include/server_prd_ltcg_helper.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/gameeventmanager.h"
#include "source2/networkvar.h"

class MaelstromCountdownTimer {
public:
    typedef MaelstromCountdownTimer ThisClass;
    virtual CSchemaClassBinding* Schema_DynamicBinding();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);
    virtual void Unk_2();
    virtual void Unk_3();

    static inline float Now()
    {
        CGlobalVarsBase* pGlobals = gpGlobals;
        if (!pGlobals)
            return 0.0f;
        return pGlobals->GetCurTime();
    }

    void Start(float flDuration)
    {
        m_timestamp = Now() + flDuration;
        m_duration = flDuration;
    }

    bool IsElapsed() const
    {
        return Now() >= m_timestamp;
    }

    CNetworkVar(float, m_duration);  // +0x08
    CNetworkVar(float, m_timestamp); // +0x0c
};
static_assert(sizeof(MaelstromCountdownTimer) == 0x10, "MaelstromCountdownTimer size");

class CDAC_Modifier_MaelstromOld : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params); // src: server.dll:0x23a260 (1481 B, 3 chunks)

    int32_t m_nBoltChancePercentage;         // +0x840 str "bolt_chance_percentage"
    int32_t m_nBoltDamage;                   // +0x844 str "bolt_damage"
    int32_t m_nBoltTargets;                  // +0x848 str "bolt_targets"
    int32_t m_nBoltSearchRadius;             // +0x84c str "bolt_search_radius"
    float m_flChainDelayTime;                // +0x850 str "chain_delay_time"
    float m_flChainCooldown;                 // +0x854 str "chain_cooldown"
    MaelstromCountdownTimer m_ChainCooldown; // +0x858 CountdownTimer
};
static_assert(offsetof(CDAC_Modifier_MaelstromOld, m_ChainCooldown) == 0x858, "m_ChainCooldown");

CModifierFunctionResult CDAC_Modifier_MaelstromOld::OnAttackLanded(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (pAttacker != GetModifierParent(this))
        return 0.0f;
    if (!m_ChainCooldown.IsElapsed())
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (!RollPseudoRandomPercentage(m_nBoltChancePercentage, 0x2f, pAttacker))
        return 0.0f;

    m_ChainCooldown.Start(m_flChainCooldown);

    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    KeyValues kv("modifier_maelstrom_chain");
    kv.SetPtr("target", pTarget);
    kv.SetInt("bolt_damage", m_nBoltDamage);
    kv.SetInt("bolt_targets", m_nBoltTargets);
    kv.SetInt("bolt_search_radius", m_nBoltSearchRadius);
    kv.SetFloat("chain_delay_time", m_flChainDelayTime);

    CBaseEntity* pAbilityEnt = EntityFromHandle(m_hAbility);
    CDAC_Ability* pAbility = pAbilityEnt ? dynamic_cast<CDAC_Ability*>(pAbilityEnt) : nullptr;
    pAttacker->AddNewModifier(GetModifierCaster(this), pAbility, "modifier_maelstrom_chain_old", &kv, false);
    return 0.0f;
}
