// src: RTTI CDAC_Modifier_Maelstrom_Rot1 (server.dll:0x274570, 2 chunks, 1702 B);
//      OnCreated server.dll:0x274390 ("bolt_chance_percentage", "bolt_damage", "bolt_targets",
//      "bolt_search_radius", "chain_delay_time", "chain_cooldown", "max_bounces_per_unit",
//      "summon_damage_increase"); str "modifier_maelstrom_chain", "target";
//      mac552 RollPseudoRandomPercentage (id 0x2f).
// Linked group with CUtlHashMap<int, float>::InsertUnconstructed (server.dll:0x2d95c0): the link removes its constant third parameter.
#define GAME_DLL
#include "../server.dll/include/server_prd_ltcg_helper.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/gameeventmanager.h"
#include "source2/networkvar.h"

class MaelstromRot1CountdownTimer {
public:
    typedef MaelstromRot1CountdownTimer ThisClass;
    virtual CSchemaClassBinding* Schema_DynamicBinding();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);
    virtual void TimerReserved2();
    virtual void TimerReserved3();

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
static_assert(sizeof(MaelstromRot1CountdownTimer) == 0x10, "MaelstromRot1CountdownTimer size");

class CDAC_Modifier_Maelstrom_Rot1 : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params); // src: server.dll:0x274570 (1702 B, 2 chunks)

    int32_t m_nBoltChancePercentage;              // +0x840 str "bolt_chance_percentage"
    int32_t m_nBoltDamage;                        // +0x844 str "bolt_damage"
    int32_t m_nBoltTargets;                       // +0x848 str "bolt_targets"
    int32_t m_nBoltSearchRadius;                  // +0x84c str "bolt_search_radius"
    int32_t m_nMaxBouncesPerUnit;                 // +0x850 str "max_bounces_per_unit"
    float m_flChainDelayTime;                     // +0x854 str "chain_delay_time"
    float m_flChainCooldown;                      // +0x858 str "chain_cooldown"
    int32_t m_nSummonDamageIncrease;              // +0x85c str "summon_damage_increase"
    MaelstromRot1CountdownTimer m_ChainCooldown;  // +0x860 CountdownTimer
};
static_assert(offsetof(CDAC_Modifier_Maelstrom_Rot1, m_ChainCooldown) == 0x860, "m_ChainCooldown");

CModifierFunctionResult CDAC_Modifier_Maelstrom_Rot1::OnAttackLanded(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (pAttacker != GetModifierParent(this))
        return 0.0f;
    if (!m_ChainCooldown.IsElapsed())
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (!RollPseudoRandomPercentage(m_nBoltChancePercentage, 0x2f, pAttacker))
        return 0.0f;

    m_ChainCooldown.Start(m_flChainCooldown);

    KeyValues kv("modifier_maelstrom_chain");
    kv.SetPtr("target", (pTarget != GetModifierParent(this)) ? pTarget : pAttacker);
    kv.SetInt("bolt_damage", m_nBoltDamage);
    kv.SetInt("offensive_damage", 0);
    kv.SetInt("bolt_targets", m_nBoltTargets);
    kv.SetInt("percentage_decrease", 0);
    kv.SetInt("support_targets", 0);
    kv.SetInt("bolt_search_radius", m_nBoltSearchRadius);
    kv.SetInt("max_bounces_per_unit", m_nMaxBouncesPerUnit);
    kv.SetInt("support_max_bounces_per_unit", 0);
    kv.SetInt("summon_damage_increase", m_nSummonDamageIncrease);
    kv.SetFloat("chain_delay_time", m_flChainDelayTime);

    CBaseEntity* pAbilityEnt = EntityFromHandle(m_hAbility);
    CDAC_Ability* pAbility = pAbilityEnt ? dynamic_cast<CDAC_Ability*>(pAbilityEnt) : nullptr;
    pAttacker->AddNewModifier(GetModifierCaster(this), pAbility, "modifier_maelstrom_chain", &kv, false);
    return 0.0f;
}
