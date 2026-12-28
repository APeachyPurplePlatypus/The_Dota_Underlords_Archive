// src: RTTI and strings of each class, named at its functions
// Callers of SetParticleControl (0x723500) that need its body: the compiler then knows that the call reads the vector and nothing else of theirs.
#include "server_particle_control_ent_callers6_ltcg.cpp"
#include "server_particle_control_body_ltcg.cpp"
#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/dac_pathfinder.h"
#include "../server.dll/include/nc1_dac_npc_callees.h"
#include <math.h>

extern bool g_bTrackParticleUpdates; // src: server.dll:0x114dde0

// as in server_linear_projectile_callers_ltcg.cpp; the combat replay does not record these updates
static inline void SetParticleControlUntrackedSys(int32_t nParticle, int32_t nControlPoint, const Vector& vecValue)
{
    g_bTrackParticleUpdates = false;
    GameParticleManager()->SetParticleControl(nParticle, nControlPoint, vecValue);
    g_bTrackParticleUpdates = true;
}

// src: str "position_x", "position_y", "Hero_Snapfire.MortimerBlob.Impact"
class CDAC_Modifier_Snapfire_Magma_Thinker : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    ParticleIndex_t m_nParticle; // +0x840 guess: name
    float m_flPositionX;  // +0x844 str "position_x"
    float m_flPositionY;  // +0x848 str "position_y"
};
static_assert(offsetof(CDAC_Modifier_Snapfire_Magma_Thinker, m_flPositionY) == 0x848, "m_flPositionY");

// src: the position shares the stack slot of the control point values, so it is a temporary as well. guess: name
inline int EmitSoundAtPosition(CDAC_NPC* pUnit, const char* pszSoundName, const Vector& vecPosition)
{
    return DACGameRules()->EmitSoundOnUnit(pUnit, true, pszSoundName, &vecPosition, false);
}

// server.dll:0x16b760 (621 B, vtable slot 68): shows the burning ground for as long as the thinker lives
void CDAC_Modifier_Snapfire_Magma_Thinker::OnCreated(KeyValues* pKV)
{
    m_flPositionX = pKV->GetFloat("position_x", 0.0f);
    m_flPositionY = pKV->GetFloat("position_y", 0.0f);

    m_nParticle = GameParticleManager()->CreateParticle(
        "particles/units/heroes/hero_snapfire/hero_snapfire_ultimate_linger.vpcf", 8, GetModifierCaster(this));
    SetParticleControlUntrackedSys(m_nParticle.m_Data, 0, Vector(m_flPositionX, m_flPositionY, 0.0f));
    SetParticleControlUntrackedSys(m_nParticle.m_Data, 1, Vector(m_flPositionX, m_flPositionY, 0.0f));
    GameParticleManager()->SetParticleControl(m_nParticle.m_Data, 2, Vector(GetDuration(), 0.0f, 0.0f));

    EmitSoundAtPosition(GetModifierParent(this), "Hero_Snapfire.MortimerBlob.Impact", Vector(m_flPositionX, m_flPositionY, 0.0f));
}

// src: str "movement_speed_pct", "turn_rate_pct", "damage"
class CDAC_Modifier_Batrider_StickyNapalm : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nMovementSpeedPct; // +0x840 str "movement_speed_pct"
    int32_t m_nTurnRatePct;      // +0x844 str "turn_rate_pct"
    int32_t m_nDamage;           // +0x848 str "damage"
    ParticleIndex_t m_nStatusFX; // +0x84c guess: name
    ParticleIndex_t m_nStackFX;  // +0x850 guess: name
    float m_flNextTime;          // +0x854 guess: name
};
static_assert(offsetof(CDAC_Modifier_Batrider_StickyNapalm, m_flNextTime) == 0x854, "m_flNextTime");

// server.dll:0xd9820 (805 B, vtable slot 68): the second effect shows the number of stacks, tens and ones
void CDAC_Modifier_Batrider_StickyNapalm::OnCreated(KeyValues* pKV)
{
    m_nMovementSpeedPct = pKV->GetInt("movement_speed_pct");
    m_nTurnRatePct = pKV->GetInt("turn_rate_pct");
    m_nDamage = pKV->GetInt("damage");

    float flScale = GetStackCount() * 0.1f;
    m_nStatusFX = GameParticleManager()->CreateParticle("particles/status_fx/status_effect_stickynapalm.vpcf", 2, GetModifierParent(this));
    GameParticleManager()->SetParticleControl(m_nStatusFX.m_Data, 1, Vector(1.0f, flScale, -1.0f));
    AddParticle(m_nStatusFX.m_Data, false, true, 13);

    float flOnes = fmodf((float)GetStackCount(), 10.0f);
    m_nStackFX = GameParticleManager()->CreateParticle("particles/units/heroes/hero_batrider/batrider_stickynapalm_stack.vpcf", 7, GetModifierParent(this));
    GameParticleManager()->SetParticleControl(m_nStackFX.m_Data, 1, Vector((float)(GetStackCount() > 9), flOnes, 0.0f));
    AddParticle(m_nStackFX.m_Data, false, false, -1, false, true);

    m_flThinkInterval = 0.0f;
    m_flNextTime = (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + 1.5f;
}

// src: str "dot_dps_per_level", "cell_row", "cell_column"
class CDAC_Modifier_Hobgen_Afterburn : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    float m_flDamagePerTick; // +0x840 str "dot_dps_per_level"
    int32_t m_nCellRow;      // +0x844 str "cell_row"
    int32_t m_nCellColumn;   // +0x848 str "cell_column"
};
static_assert(offsetof(CDAC_Modifier_Hobgen_Afterburn, m_nCellColumn) == 0x848, "m_nCellColumn");

// server.dll:0x38c9e0 (602 B, vtable slot 68): the fire stands on the centre of a board cell
void CDAC_Modifier_Hobgen_Afterburn::OnCreated(KeyValues* pKV)
{
    m_flThinkInterval = gpGlobals->m_flTickInterval;
    m_flThinkTimeAccumulator = 0.0f;
    m_flDamagePerTick = pKV->GetInt("dot_dps_per_level") * gpGlobals->m_flTickInterval;
    m_nCellRow = pKV->GetInt("cell_row");
    m_nCellColumn = pKV->GetInt("cell_column");
    Vector vecCell = BoardPositionToWorld(g_DACPathfinder.GetCell(CDAC_Pathfinder::ClampPosition(m_nCellRow, m_nCellColumn))->m_Position);

    CDAC_NPC* pParent = GetModifierParent(this);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle(
        "particles/underlords/hobgen/hobgen_explosivo_afterburn.vpcf", 2, pParent, nullptr, GetModifierCaster(this));
    SetParticleControlUntrackedSys(nFXIndex.m_Data, 0, vecCell);
    AddParticle(nFXIndex.m_Data);
}

// src: str "bonus_attack_speed", "evasion_chance", "particles/units/heroes/hero_arc_warden/arc_warden_magnetic.vpcf"
class CDAC_Modifier_ArcWarden_MagneticFieldAura : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nBonusAttackSpeed; // +0x840 str "bonus_attack_speed"
    int32_t m_nEvasionChance;    // +0x844 str "evasion_chance"
    Vector m_vecCenter;          // +0x848 guess: name
};
static_assert(offsetof(CDAC_Modifier_ArcWarden_MagneticFieldAura, m_vecCenter) == 0x848, "m_vecCenter");

// server.dll:0x132d80 (918 B, vtable slot 68): the field covers the board cell the unit stands on
void CDAC_Modifier_ArcWarden_MagneticFieldAura::OnCreated(KeyValues* pKV)
{
    m_nBonusAttackSpeed = pKV->GetInt("bonus_attack_speed");
    m_nEvasionChance = pKV->GetInt("evasion_chance");
    m_vecCenter = BoardCellToWorld(WorldToBoardCell(UnitOrigin(GetModifierParent(this))));

    Vector vecParticle(m_vecCenter.x, m_vecCenter.y, 10.0f);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_arc_warden/arc_warden_magnetic.vpcf", 8, GetModifierParent(this));
    SetParticleControlUntrackedSys(nFXIndex.m_Data, 0, vecParticle);
    GameParticleManager()->SetParticleControl(nFXIndex.m_Data, 1, Vector(64.0f, 64.0f, 64.0f));
    GameParticleManager()->SetParticleControl(nFXIndex.m_Data, 2, Vector(GetDuration(), GetDuration(), GetDuration()));
    GameParticleManager()->SetParticleFoWProperties(nFXIndex.m_Data, 0, -1, 128.0f);
    AddParticle(nFXIndex.m_Data);
}
