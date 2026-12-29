// src: RTTI CDAC_Modifier_Synergy_Primordial; str "modifier_arc_warden_clone_tag", "modifier_primordial_bonus", "modifier_primordial_malefice_killer"
// CreateNPCByIndex does not read its seventh argument, so the shipped caller does not store it; the included source holds its body.
#include "server_create_npc_callers_ltcg.cpp"
#include "source2/server_dac_modifier_synergy_primordial.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0
extern const Vector vec3_invalid; // src: public SDK mathlib/vector.h; server.dll:0x1134bf0
bool operator==(const Vector& a, const Vector& b); // src: server.dll:0x0a3960

// guess: name (public SDK CBaseEntity::GetAbsAngles)
static inline const QAngle& UnitAngles(const CDAC_NPC* pUnit)
{
    CGameSceneNode* pNode = pUnit->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_angAbsRotation;
}

// server.dll:0x33c600 (1507 B): a dying primordial leaves eidolons, which take over its malefice.
CModifierFunctionResult CDAC_Modifier_Synergy_Primordial::OnDeath(const CModifierParams& params)
{
    CDAC_NPC* pDead = ToDACNPC(EntityFromHandle(params.hunit));
    if (pDead != GetModifierParent(this) || pDead->m_nUnitID == GetSynergyLevelValue(m_vecUnitID, GetSynergyLevel()))
        return 0.0f;
    if (EntityFromHandle(pDead->m_hSummonOwner) && !pDead->m_bSpecialSummon)
        return 0.0f;
    if (DACGameRules()->m_pGameMode->AreThreeStarAbilitiesEnabled() && pDead->m_pModifierManager->FindModifierByName("modifier_arc_warden_clone_tag", nullptr))
        return 0.0f;

    for (int i = 0; i < GetSynergyLevelValue(m_vecAmount, GetSynergyLevel()); ++i) {
        Vector vecPosition = FindEidolonSpawnPosition();
        if (vecPosition == vec3_invalid)
            break;

        const int nTeam = GetParent()->m_iTeamNum;
        CDAC_NPC* pEidolon = SummonUnit(GetSynergyLevelValue(m_vecUnitID, GetSynergyLevel()), GetSynergyLevelValue(m_vecRank, GetSynergyLevel()),
                                        nTeam, vecPosition, vec3_angle, GetParent());
        if (!pEidolon)
            continue;

        CDAC_Modifier_Primordial_Bonus* pBonus =
            static_cast<CDAC_Modifier_Primordial_Bonus*>(pDead->m_pModifierManager->FindModifierByName("modifier_primordial_bonus", nullptr));
        if (pBonus) {
            KeyValues kv("modifier_primordial_malefice_killer");
            kv.SetInt("damage", pBonus->m_nDamage);
            kv.SetFloat("malefice_duration", pBonus->m_flMaleficeDuration);
            kv.SetFloat("tick_rate", pBonus->m_flTickRate);
            kv.SetFloat("stun_duration", pBonus->m_flStunDuration);
            pEidolon->AddNewModifier(pDead, GetModifierAbility(this), "modifier_primordial_malefice_killer", &kv, false);
        }
        pEidolon->m_pGameSceneNode->SetAbsAngles(UnitAngles(GetParent()));
        DACGameRules_RecordSummonedUnit(DACGameRules(), GetParent(), pEidolon);
    }
    return 0.0f;
}
