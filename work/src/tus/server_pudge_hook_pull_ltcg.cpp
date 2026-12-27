// Pudge's hook pulls its victim in. src: RTTI CDAC_Modifier_Pudge_MeatHook_HookAndPull (vtable slot 21); str "modifier_pudge_force_attack_hooked"
// The shipped code keeps registers over the calls of 0x2a4660 and 0x0cb2d0 and does not pass the unread parameters of 0x2a2d00: the bodies
// come from the included sources.
#include "server_area_effect_callers_ltcg.cpp"
#include "server_remove_modifier_by_name_ltcg.cpp"
#include "../server.dll/include/dac_unit_origin.h"
#include "../server.dll/include/h4_dac_board_cell.h"
#include "../server.dll/include/nc1_dac_npc_callees.h"

// Members as in 0x10bbd0_CDAC_Modifier_Pudge_MeatHook_HookAndPull_OnDestroy.cpp
class CDAC_Modifier_Pudge_MeatHook_HookAndPull : public CDAC_Modifier {
public:
    bool UpdateMotion(float flDeltaTime) override;

    int32_t m_nDamage;         // +0x840 str "damage"
    int32_t m_nHookSpeed;      // +0x844 str "hook_speed"
    Vector m_vecDestination;   // +0x848 str "destination"
    Vector m_vecPosition;      // +0x854 guess: name
    bool m_bReturning;         // +0x860 guess: name
    ParticleIndex_t m_nHookFX; // +0x864
};
static_assert(offsetof(CDAC_Modifier_Pudge_MeatHook_HookAndPull, m_nHookFX) == 0x864, "m_nHookFX");

// src: public Source SDK mathlib/mathlib.h
inline bool CloseEnough(const Vector& a, const Vector& b, float epsilon)
{
    return fabsf(a.x - b.x) <= epsilon && fabsf(a.y - b.y) <= epsilon && fabsf(a.z - b.z) <= epsilon;
}

// server.dll:0x10ad70 (1,573 B): moves the victim with the hook; at the destination it settles in its cell and the enemies beside it attack it
bool CDAC_Modifier_Pudge_MeatHook_HookAndPull::UpdateMotion(float flDeltaTime)
{
    if (!m_bReturning)
        return true;

    SetAbsOrigin(GetModifierParent(this), m_vecPosition);
    float flHalfStep = m_nHookSpeed * gpGlobals->m_flTickInterval * 0.5f;
    if (CloseEnough(m_vecPosition, m_vecDestination, flHalfStep)) {
        CUtlVector<CDAC_NPC*> vecEnemies = FindUnitsInCellRange(GetModifierParent(this)->m_iTeamNum, UnitOrigin(GetModifierParent(this)), 1, 2, 0x37, 0x10, FIND_ANY_ORDER);
        for (CDAC_NPC* pEnemy : vecEnemies) {
            KeyValues kv("modifier_pudge_force_attack_hooked");
            pEnemy->AddNewModifier(GetParent(), GetModifierAbility(this), "modifier_pudge_force_attack_hooked", &kv, false);
        }
        DACBoardCell_t cell = WorldToBoardCell(UnitOrigin(GetModifierParent(this)));
        SetAbsOrigin(GetModifierParent(this), BoardCellToWorld(cell));
        Server_DACModifierDestroy(this, false, nullptr, nullptr);
    }
    return false;
}
