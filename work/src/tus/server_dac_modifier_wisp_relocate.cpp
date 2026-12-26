// src: RTTI and strings; server.dll:0x1546a0

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/shared_exact_utils_g16.h"

// Remembers where the unit was and brings it back there at the end.
class CDAC_Modifier_Wisp_Relocate : public CDAC_Modifier {
public:
    void OnIntervalThink() override; // src: server.dll:0x1546a0
};

void CDAC_Modifier_Wisp_Relocate::OnIntervalThink() {
    const float k_flNeverAgain = 99999.0f; // guess: name

    m_flThinkInterval = k_flNeverAgain;
    KeyValues kv("modifier_wisp_relocate_return");
    kv.SetFloat("return_time", GetDuration());
    kv.SetString("position", SharedVarArgs("%f %f %f", GetModifierParent(this)->m_pGameSceneNode->GetAbsOrigin().x,
                                           GetModifierParent(this)->m_pGameSceneNode->GetAbsOrigin().y,
                                           GetModifierParent(this)->m_pGameSceneNode->GetAbsOrigin().z));
    GetModifierParent(this)->AddNewModifier(LookupModifierCaster(this), LookupModifierAbility(this), "modifier_wisp_relocate_return", &kv, false);
}
