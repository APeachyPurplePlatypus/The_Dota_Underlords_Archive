// src: RTTI CDAC_Ability_Gyrocopter_Call_Down (vtable slot 245); key, modifier, particle, attachment and sound names
// The shipped code does not pass the unread parameters of 0x725f60 and shares one stack slot between the vectors for 0x723500: both bodies are in this link.
#include "server_particle_control_callers_ltcg.cpp"
#include "source2/dac_ability_lists.h"
#include "source2/shared_exact_utils_g16.h"
#include "../server.dll/include/dac_ability_owner_handles.h"
#include "../server.dll/include/dac_particle_untracked.h"

// One update that the combat replay does not record, on the manager as the callers of this group name it (see dac_particle_untracked.h). guess: name
static inline void SetParticleControlOutsideReplay(ParticleIndex_t nFXIndex, int32_t nControlPoint, const Vector& vecValue)
{
    g_bTrackParticleUpdates = false;
    GameParticleManager()->SetParticleControl(nFXIndex.m_Data, nControlPoint, vecValue);
    g_bTrackParticleUpdates = true;
}

static inline CDAC_NPC* GetCastTargetUnit(const CDAC_Ability* pAbility) { return ToDACNPC(EntityFromHandle(pAbility->m_hCastTarget)); }

// As in server_particle_control_area_callers3_ltcg.cpp; the copy of the position shares its stack slot with the vectors of the particles. guess: name
static inline int EmitSoundAtUnitPosition(CDAC_NPC* pUnit, const char* pszSoundName, Vector vecPosition)
{
    return DACGameRules()->EmitSoundOnUnit(pUnit, true, pszSoundName, &vecPosition, false);
}

// server.dll:0x0d6960 (4,031 B): marks the target area, lets two rockets fall and gives the modifier that deals the damage
void CDAC_Ability_Gyrocopter_Call_Down::OnSpellStart()
{
    const int k_nUnitsPerCell = 128;
    KeyValues kv("modifier_gyrocopter_call_down");
    kv.SetFloat("slow_first", GetLevelSpecialValue(m_vecSlowFirst, m_iLevel));
    kv.SetFloat("slow_second", GetLevelSpecialValue(m_vecSlowSecond, m_iLevel));
    int nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    kv.SetInt("radius", nRadius);
    kv.SetInt("slow_duration_first", GetLevelSpecialValue(m_vecSlowDurationFirst, m_iLevel));
    kv.SetInt("slow_duration_second", GetLevelSpecialValue(m_vecSlowDurationSecond, m_iLevel));
    kv.SetInt("damage_first", GetLevelSpecialValue(m_vecDamageFirst, m_iLevel));
    kv.SetInt("damage_second", GetLevelSpecialValue(m_vecDamageSecond, m_iLevel));
    kv.SetInt("damage_second_scepter", GetLevelSpecialValue(m_vecDamageSecondScepter, m_iLevel));
    kv.SetString("position", SharedVarArgs("%f %f %f", UnitOrigin(GetCastTargetUnit(this)).x, UnitOrigin(GetCastTargetUnit(this)).y, UnitOrigin(GetCastTargetUnit(this)).z));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_gyrocopter_call_down", &kv, false);

    int nBlastRange = nRadius * k_nUnitsPerCell;

    ParticleIndex_t nFirstRocketFX = GameParticleManager()->CreateParticle("particles/units/heroes/hero_gyrocopter/gyro_calldown_first.vpcf", 2, GetOwnerUnit(this), nullptr, GetOwnerUnit(this));
    GameParticleManager()->SetParticleControlEnt(nFirstRocketFX, 0, GetAbilityCaster(this), 4, "attach_rocket1", UnitOrigin(GetAbilityCaster(this)));
    SetParticleControlOutsideReplay(nFirstRocketFX, 1, UnitOrigin(GetCastTargetUnit(this)));
    GameParticleManager()->SetParticleControl(nFirstRocketFX.m_Data, 5, Vector(nBlastRange, -nBlastRange, -nBlastRange));
    GameParticleManager()->SetParticleFoWProperties(nFirstRocketFX.m_Data, 1, -1, nBlastRange);
    GameParticleManager()->ReleaseParticleIndex(nFirstRocketFX);

    ParticleIndex_t nSecondRocketFX = GameParticleManager()->CreateParticle("particles/units/heroes/hero_gyrocopter/gyro_calldown_second.vpcf", 2, GetOwnerUnit(this), nullptr, GetOwnerUnit(this));
    GameParticleManager()->SetParticleControlEnt(nSecondRocketFX, 0, GetAbilityCaster(this), 4, "attach_rocket2", UnitOrigin(GetAbilityCaster(this)));
    SetParticleControlOutsideReplay(nSecondRocketFX, 1, UnitOrigin(GetCastTargetUnit(this)));
    GameParticleManager()->SetParticleControl(nSecondRocketFX.m_Data, 5, Vector(nBlastRange, -nBlastRange, -nBlastRange));
    GameParticleManager()->SetParticleFoWProperties(nSecondRocketFX.m_Data, 1, -1, nBlastRange);
    GameParticleManager()->ReleaseParticleIndex(nSecondRocketFX);

    ParticleIndex_t nMarkerFX = GameParticleManager()->CreateParticle("particles/units/heroes/hero_gyrocopter/gyro_calldown_marker.vpcf", 2, GetOwnerUnit(this), nullptr, GetOwnerUnit(this));
    SetParticleControlOutsideReplay(nMarkerFX, 0, UnitOrigin(GetCastTargetUnit(this)));
    GameParticleManager()->SetParticleControl(nMarkerFX.m_Data, 1, Vector(nBlastRange, -nBlastRange, -nBlastRange));
    GameParticleManager()->ReleaseParticleIndex(nMarkerFX);

    EmitSoundAtUnitPosition(GetAbilityCaster(this), "Hero_Gyrocopter.CallDown.Fire", UnitOrigin(GetCastTargetUnit(this)));
}
