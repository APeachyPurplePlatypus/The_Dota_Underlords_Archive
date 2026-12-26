// src: RTTI .?AVCDAC_Modifier_EnnoGrappleOut@@ (CDAC_Modifier vtable slot 68, OnCreated(KeyValues*));
//      str "stun_duration"; imp vstdlib.dll!RandomFloat;
//      calls 0x759ea0 (CGameSceneNode::SetAbsAngles), 0x20dca0 / 0x20b8c0 (RecordStartGesture, activity 0x6e0),
//      0xbe0910 (KeyValues::GetFloat), 0xc0593c (__RTDynamicCast CBaseEntity -> CDAC_Ability), 0x2a2d00 (CDAC_Modifier::Destroy).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_gesture.h"
#include "source2/server_dac_underlord_thinker.h"
#include "source2/tier1/keyvalues.h"

extern "C" __declspec(dllimport) float RandomFloat(float flMinVal, float flMaxVal); // src: imp:vstdlib.dll!RandomFloat
void SetSceneNodeAbsAngles(CGameSceneNode* pNode, const QAngle* pAngles);            // src: server.dll:0x759ea0 guess: name
void DestroyModifier(CDAC_Modifier* pModifier, bool bPurged);                        // src: server.dll:0x2a2d00 guess: name

class CDAC_Modifier_EnnoGrappleOut : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nGrappleState; // +0x840 guess: field before m_flStunDuration
    float m_flStunDuration;  // +0x844 str "stun_duration"
};
static_assert(offsetof(CDAC_Modifier_EnnoGrappleOut, m_flStunDuration) == 0x844, "m_flStunDuration");

// server.dll:0x383750 (803 B, 5 chunks)
void CDAC_Modifier_EnnoGrappleOut::OnCreated(KeyValues* pKV)
{
    QAngle ang(0.0f, RandomFloat(0.0f, 360.0f), 0.0f);
    SetSceneNodeAbsAngles(GetModifierParent(this)->m_pGameSceneNode, &ang);
    RecordStartGesture(GetModifierParent(this), 0x6e0, 0.1f, 0.1f, 9, 0.0f);
    m_flStunDuration = pKV->GetFloat("stun_duration", 0.0f);
    m_flThinkInterval = 0.35f;
    m_flThinkTimeAccumulator = 0.0f;

    CBaseEntity* pAbilityEnt = EntityFromHandle(m_hAbility);
    if (pAbilityEnt) {
        (void)dynamic_cast<CDAC_Ability*>(pAbilityEnt);
    }

    CDAC_NPC* pParent = GetModifierParent(this);
    for (int i = pParent->m_pModifierManager->m_modifierlist.Count() - 1; i >= 0; --i) {
        CDAC_ModifierManager* pMgr = pParent->m_pModifierManager;
        if (i >= pMgr->m_modifierlist.Count())
            continue;
        CDAC_Modifier* pMod = static_cast<CDAC_Modifier*>(pMgr->m_modifierlist[i]);
        if (!pMod || pMod->m_bMarkedForDeletion)
            continue;
        if (pMod->IsPermanent())
            continue;
        if (pMod->DestroyOnExpire() && pMod->IsDebuff()) {
            pMod->IsDebuff();
            if (!pMod->IsStunDebuff()) {
                DestroyModifier(pMod, true);
            }
        }
    }
}
