// src: RTTI CDAC_Modifier_Wisp_Tether; str "modifier_wisp_tether", "modifier_wisp_tether_pull"
// More callers of 0x2a2d00. The bodies of 0x2a2d00 (does not match) and 0x2a4660 and the caller that passes true come with the included source.
#include "server_modifier_destroy_callers2_ltcg.cpp"
#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"
#include "../server.dll/include/dac_unit_origin.h"

void Server_WispClearTether(CDAC_Ability* pAbility); // src: server.dll:0x151cb0

class CDAC_Modifier_Wisp_Tether : public CDAC_Modifier {
public:
    void OnIntervalThink() override;

    bool m_bTetherActive;            // +0x840 guess: name, as in 0x152800
    CHandle<CBaseEntity> m_hTarget;  // +0x844 str "target"
    int32_t m_nTetherBreakDistance;  // +0x848 str "tether_break_distance"
};
static_assert(offsetof(CDAC_Modifier_Wisp_Tether, m_nTetherBreakDistance) == 0x848, "m_nTetherBreakDistance");

// server.dll:0x152940 (733 B, slot 67)
void CDAC_Modifier_Wisp_Tether::OnIntervalThink()
{
    CBaseEntity* pTarget = EntityFromHandle(m_hTarget);
    if (pTarget && pTarget->IsAlive()) {
        if (!GetModifierCaster(this)->m_pModifierManager->FindModifierByName("modifier_wisp_tether_pull", nullptr)) {
            CDAC_NPC* pTargetUnit = ToDACNPC(EntityFromHandle(m_hTarget));
            int nBreakDistance = m_nTetherBreakDistance;
            CDAC_NPC* pCaster = GetModifierCaster(this);
            Vector vecDelta = UnitOrigin(pTargetUnit) - UnitOrigin(pCaster);
            vecDelta.z = 0.0f;
            if ((int)floorf(VectorNormalize(vecDelta) / 128.0f) > nBreakDistance) {
                if (CDAC_Ability* pAbility = GetModifierAbility(this))
                    Server_WispClearTether(pAbility);
            }
        }
    } else {
        Server_DACModifierDestroy(this, false, nullptr, nullptr);
    }
}
