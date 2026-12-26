// src: RTTI and strings; server.dll:0x24a840, 0x394cb0

#include "../server.dll/include/dac_modifier_events.h"
#include "../server.dll/include/h4_dac_board_cell.h"
#include "source2/server_dac_particlemgr.h"
#include "source2/tier1/keyvalues.h"

// The expanding ring of the item.
class CDAC_Modifier_Shivas_Guard_Old_Blast : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // src: server.dll:0x24a840

    float m_flCurrentRadius;             // +0x840 guess: name; the think function 0x24aa10 adds speed * elapsed time
    float m_flLastThinkTime;             // +0x844 guess: name
    CUtlVector<CHandle<CDAC_NPC>> m_vecHitUnits; // +0x848 guess: name and element type
    int32_t m_nBlastSpeed;               // +0x860 "blast_speed"
    int32_t m_nBlastRadius;              // +0x864 "blast_radius"
    int32_t m_nBlastDamage;              // +0x868 "blast_damage"
    int32_t m_nBlastDebuffMoveSpeed;     // +0x86c "blast_debuff_move_speed"
    int32_t m_nBlastDebuffAttackSpeed;   // +0x870 "blast_debuff_attack_speed"
    float m_flBlastDebuffDuration;       // +0x874 "blast_debuff_duration"
};
static_assert(offsetof(CDAC_Modifier_Shivas_Guard_Old_Blast, m_flCurrentRadius) == 0x840, "CDAC_Modifier_Shivas_Guard_Old_Blast::m_flCurrentRadius offset");
static_assert(offsetof(CDAC_Modifier_Shivas_Guard_Old_Blast, m_nBlastSpeed) == 0x860, "CDAC_Modifier_Shivas_Guard_Old_Blast::m_nBlastSpeed offset");

void CDAC_Modifier_Shivas_Guard_Old_Blast::OnCreated(KeyValues* pKV) {
    const int k_nAttachAbsOriginFollow = 1; // guess: name

    m_nBlastSpeed = pKV->GetInt("blast_speed");
    m_nBlastRadius = pKV->GetInt("blast_radius");
    m_nBlastDamage = pKV->GetInt("blast_damage");
    m_nBlastDebuffMoveSpeed = pKV->GetInt("blast_debuff_move_speed");
    m_nBlastDebuffAttackSpeed = pKV->GetInt("blast_debuff_attack_speed");
    m_flBlastDebuffDuration = pKV->GetFloat("blast_debuff_duration");
    m_flThinkInterval = 0.0f;
    m_flThinkTimeAccumulator = 0.0f;
    m_flCurrentRadius = 0.0f;
    m_flLastThinkTime = GetCurrentTime();
    ParticleIndex_t nParticle = g_pDACParticleManager->CreateParticle(
        "particles/items2_fx/shivas_guard_active.vpcf", k_nAttachAbsOriginFollow, GetModifierCaster(this));
    g_pDACParticleManager->SetParticleControl(nParticle.m_Data, 1, Vector(m_nBlastRadius, m_flBlastDebuffDuration, m_nBlastSpeed));
    g_pDACParticleManager->ReleaseParticleIndex(nParticle);
}

class CDAC_Modifier_JullPassive : public CDAC_Modifier {
public:
    bool GetAuraEntityReject(CDAC_NPC* pEntity) override; // src: server.dll:0x394cb0
};

// With the talent, the aura reaches the other units in the row of its owner.
bool CDAC_Modifier_JullPassive::GetAuraEntityReject(CDAC_NPC* pEntity) {
    if (FUN_2bfec0(GetModifierCaster(this), "jull_talent_03") && pEntity != GetModifierCaster(this)) {
        int nEntityRow = WorldToBoardCell(pEntity->m_pGameSceneNode->GetAbsOrigin()).m_nRow;
        int nParentRow = WorldToBoardCell(GetModifierParent(this)->m_pGameSceneNode->GetAbsOrigin()).m_nRow;
        if (nEntityRow == nParentRow) {
            return false;
        }
    }
    return true;
}
