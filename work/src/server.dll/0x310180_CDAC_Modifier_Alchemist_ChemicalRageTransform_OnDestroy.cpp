// src: RTTI CDAC_Modifier_Alchemist_ChemicalRageTransform (vtable slot 71 = 0x310180, 585 B);
//      str "modifier_alchemist_chemical_rage", "attack_speed", "duration".
#include "include/gm1_dac_entity_lookup.h"
#include "include/dac_modifier_caster_handle.h"

class CDAC_Modifier_Alchemist_ChemicalRageTransform : public CDAC_Modifier {
public:
    void OnDestroy() override; // slot 71, server.dll:0x310180

    int32_t m_nAttackSpeed; // +0x840 str "attack_speed"
    float m_flRageDuration; // +0x844 str "duration"
};
static_assert(offsetof(CDAC_Modifier_Alchemist_ChemicalRageTransform, m_nAttackSpeed) == 0x840, "m_nAttackSpeed");
static_assert(offsetof(CDAC_Modifier_Alchemist_ChemicalRageTransform, m_flRageDuration) == 0x844, "m_flRageDuration");

void CDAC_Modifier_Alchemist_ChemicalRageTransform::OnDestroy()
{
    KeyValues kv("modifier_alchemist_chemical_rage");
    kv.SetInt("attack_speed", m_nAttackSpeed);
    kv.SetFloat("duration", m_flRageDuration);
    GetCasterUnit(this)->AddNewModifier(
        GetCasterUnit(this), GetSourceAbility(this), "modifier_alchemist_chemical_rage", &kv, false);
}
