// src: RTTI CDAC_Ability_Viper_NetherToxin, server.dll vtable slot 245; strings: the modifier, key, sound and particle names below
#include "include/dac_modifier_events.h"
#include "include/nc1_dac_npc_callees.h"
#include "include/dac_unit_origin.h"
#include "source2/shared_exact_utils_g16.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_Viper_NetherToxin : public CDAC_Ability {
public:
    void OnSpellStart() override;

    // lists named after the modifier key that each one fills
    CUtlVector<float> m_vecDuration; // +0x538 "duration"
    CUtlVector<float> m_vecDamage; // +0x550 "damage"
    CUtlVector<int32_t> m_vecRadius; // +0x568 "radius"
};
static_assert(offsetof(CDAC_Ability_Viper_NetherToxin, m_vecRadius) == 0x568, "m_vecRadius");

// server.dll:0xda8b0 (1,531 B)
void CDAC_Ability_Viper_NetherToxin::OnSpellStart()
{
    Vector vecPosition = BoardCellToWorld(WorldToBoardCell(UnitOrigin(ToDACNPC(EntityFromHandle(m_hCastTarget)))));
    KeyValues kv("viper_nethertoxin");
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    kv.SetInt("radius", GetLevelSpecialValue(m_vecRadius, m_iLevel));
    kv.SetInt("damage", (int)GetLevelSpecialValue(m_vecDamage, m_iLevel));
    kv.SetString("position", SharedVarArgs("%f %f %f", vecPosition.x, vecPosition.y, vecPosition.z));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_viper_nethertoxin", &kv, false);
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_viper_nethertoxin_root", &kv, false);
}
