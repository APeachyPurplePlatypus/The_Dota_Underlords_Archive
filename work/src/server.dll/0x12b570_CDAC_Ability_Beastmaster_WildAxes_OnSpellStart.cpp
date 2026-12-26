// src: RTTI CDAC_Ability_Beastmaster_WildAxes, server.dll vtable slot 245; str "modifier_beastmaster_wild_axes", "axe_damage", "damage_amp", "spread", "radius", "duration"
#include "include/dac_modifier_events.h"
#include "include/nc1_dac_npc_callees.h"
#include "include/dac_unit_origin.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "include/dac_ability_owner_handles.h"

// The cells of the board; GetCell as in 0x0cc3a0_CDAC_Ability_Enno_PoisonSpin.cpp
struct DACBoardCellEntry_t {
    DACBoardCell_t m_Cell; // +0x00 read as one 8-byte value here; row and column of the cell guess: name
};

struct DACBoardCellGrid_t {
    DACBoardCellEntry_t* m_Cells[8][8];

    DACBoardCellEntry_t* GetCell(const DACBoardCell_t& cell) const
    {
        if (static_cast<uint32_t>(cell.m_nColumn) > 7u || static_cast<uint32_t>(cell.m_nRow) > 7u)
            return nullptr;
        return m_Cells[cell.m_nRow][cell.m_nColumn];
    }
};
extern DACBoardCellGrid_t g_BoardCellGrid; // src: server.dll:0x12751e8

class CDAC_Ability_Beastmaster_WildAxes : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecAxeDamage; // +0x538 "axe_damage"
    CUtlVector<int32_t> m_vecDamageAmp; // +0x550 "damage_amp"
    CUtlVector<int32_t> m_vecSpread; // +0x568 "spread"
    CUtlVector<int32_t> m_vecRadius; // +0x580 "radius"
    CUtlVector<int32_t> m_vecRange; // +0x598 length of the throw guess: name
    CUtlVector<float> m_vecDuration; // +0x5b0 "duration"
};
static_assert(offsetof(CDAC_Ability_Beastmaster_WildAxes, m_vecDuration) == 0x5b0, "m_vecDuration");

// server.dll:0x12b570 (1,742 B): throws the axes to the cell that lies the range away in the direction of the target
void CDAC_Ability_Beastmaster_WildAxes::OnSpellStart()
{
    Vector vecTarget = UnitOrigin(ToDACNPC(EntityFromHandle(m_hCastTarget)));
    Vector vecDirection = vecTarget - UnitOrigin(GetAbilityCaster(this));
    VectorNormalize(vecDirection);
    float flRange = (float)GetLevelSpecialValue(m_vecRange, m_iLevel);
    DACBoardCell_t cell = g_BoardCellGrid.GetCell(WorldToBoardCell(UnitOrigin(GetAbilityCaster(this)) + vecDirection * flRange))->m_Cell;
    KeyValues kv("modifier_beastmaster_wild_axes");
    kv.SetFloat("x", (float)(cell.m_nColumn * 128 - 448));
    kv.SetFloat("y", (float)(cell.m_nRow * 128 - 448));
    kv.SetInt("axe_damage", GetLevelSpecialValue(m_vecAxeDamage, m_iLevel));
    kv.SetInt("damage_amp", GetLevelSpecialValue(m_vecDamageAmp, m_iLevel));
    kv.SetInt("spread", GetLevelSpecialValue(m_vecSpread, m_iLevel));
    kv.SetInt("radius", GetLevelSpecialValue(m_vecRadius, m_iLevel));
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_beastmaster_wild_axes", &kv, false);
}
