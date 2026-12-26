// src: RTTI CDAC_Modifier_Maelstrom (server.dll:0x272e20, 4 chunks, 1918 B);
//      OnCreated server.dll:0x272cd0 ("bolt_chance_percentage", "bolt_damage", "bolt_targets",
//      "support_targets", "offensive_damage", "bolt_search_radius", "chain_delay_time",
//      "chain_cooldown", "percentage_decrease", "max_bounces_per_unit", "support_max_bounces_per_unit");
//      str "modifier_maelstrom_chain", "target", "summon_damage_increase";
//      mac552 RollPseudoRandomPercentage (id 0x2f).
// Linked group with CUtlHashMap<int, float>::InsertUnconstructed (server.dll:0x2d95c0): the link removes its constant third parameter.
#define GAME_DLL
#include "../server.dll/include/server_prd_ltcg_helper.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/gameeventmanager.h"
#include "source2/networkvar.h"

class MaelstromNewCountdownTimer {
public:
    typedef MaelstromNewCountdownTimer ThisClass;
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
static_assert(sizeof(MaelstromNewCountdownTimer) == 0x10, "MaelstromNewCountdownTimer size");

class CDAC_Modifier_Maelstrom : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params); // src: server.dll:0x272e20 (1918 B, 4 chunks)

    int32_t m_nBoltChancePercentage;             // +0x840 str "bolt_chance_percentage"
    int32_t m_nBoltDamage;                       // +0x844 str "bolt_damage"
    int32_t m_nOffensiveDamage;                  // +0x848 str "offensive_damage"
    int32_t m_nBoltTargets;                      // +0x84c str "bolt_targets"
    int32_t m_nSupportTargets;                   // +0x850 str "support_targets"
    int32_t m_nBoltSearchRadius;                 // +0x854 str "bolt_search_radius"
    int32_t m_nMaxBouncesPerUnit;                // +0x858 str "max_bounces_per_unit"
    int32_t m_nSupportMaxBouncesPerUnit;         // +0x85c str "support_max_bounces_per_unit"
    float m_flChainDelayTime;                    // +0x860 str "chain_delay_time"
    float m_flChainCooldown;                     // +0x864 str "chain_cooldown"
    float m_flPercentageDecrease;                // +0x868 str "percentage_decrease"
    MaelstromNewCountdownTimer m_ChainCooldown;  // +0x870 CountdownTimer
};
static_assert(offsetof(CDAC_Modifier_Maelstrom, m_ChainCooldown) == 0x870, "m_ChainCooldown");

CModifierFunctionResult CDAC_Modifier_Maelstrom::OnAttackLanded(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (pAttacker != GetModifierParent(this) && pTarget != GetModifierParent(this))
        return 0.0f;
    if (pTarget == GetModifierParent(this) && !HasDefensiveGem())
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
    kv.SetInt("offensive_damage", static_cast<int32_t>(static_cast<float>(m_nOffensiveDamage) * (100.0f - m_flPercentageDecrease) / 100.0f));
    kv.SetInt("bolt_targets", m_nBoltTargets);
    kv.SetInt("percentage_decrease", static_cast<int32_t>(m_flPercentageDecrease));
    kv.SetInt("support_targets", m_nSupportTargets);
    kv.SetInt("bolt_search_radius", m_nBoltSearchRadius);
    kv.SetInt("max_bounces_per_unit", m_nMaxBouncesPerUnit);
    kv.SetInt("support_max_bounces_per_unit", m_nSupportMaxBouncesPerUnit);
    kv.SetFloat("chain_delay_time", m_flChainDelayTime);
    kv.SetInt("summon_damage_increase", 0);

    CBaseEntity* pAbilityEnt = EntityFromHandle(m_hAbility);
    CDAC_Ability* pAbility = pAbilityEnt ? dynamic_cast<CDAC_Ability*>(pAbilityEnt) : nullptr;
    pAttacker->AddNewModifier(GetModifierCaster(this), pAbility, "modifier_maelstrom_chain", &kv, false);
    return 0.0f;
}
