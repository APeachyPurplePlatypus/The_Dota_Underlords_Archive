#pragma once
// src: schema CDAC_NPC (m_fUnderPowerModifierIncrement +0x874, m_nRank +0x470), RTTI CDAC_Modifier_* (OnCreated = vtable slot 68, +0x220).
// Shared declarations for CDAC_Modifier OnCreated(KeyValues*) hooks that read their KeyValues into members and
// then reach the parent or caster unit through the inline entity-handle lookup of w174_dac_entity_lookup.h.
// The schema types m_fUnderPowerModifierIncrement as a float (type id 0xf00000000000000a, the id of every other
// float field such as m_flTimeOfDeath); server_entities.h declares it uint32_t, so it is read here as float
// (request logged in work/notes/FOR_AGY.md). Shipped code stores it with movss.

#include <xmmintrin.h>

#include "w174_dac_entity_lookup.h"

// CDAC_NPC::m_fUnderPowerModifierIncrement (+0x874) as the float the schema declares.
inline float& UnderPowerModifierIncrement(CDAC_NPC* pUnit)
{
    return reinterpret_cast<float&>(pUnit->m_fUnderPowerModifierIncrement);
}

// Source SDK public/mathlib/vector.h helpers (VectorCopy, VectorSubtract, VectorDivide, VectorLength, FastSqrt) and the
// Vector operators: from the shared header since 2026-11-29 (cl1; the private copies that stood here were the same text).
#include "../../../include/source2/mathlib/vector_inlines.h"

// src: imp vstdlib.dll!RandomFloat (exported unmangled, so C linkage)
extern "C" __declspec(dllimport) float RandomFloat(float flMinVal, float flMaxVal);

// server.dll:0x2bfec0 (205 B + chunks): finds the named talent of the unit's player through CDACGameRules
// (team byte +0x23f selects the player); null when the unit is null or the player does not have it.
// The result is a CDAC_Talent (server.dll:0x394c00 reads its KeyValues at +0x58, CDAC_Talent::m_pTalentKV).
class CDAC_Talent;
CDAC_Talent* FUN_2bfec0(CDAC_NPC* pUnit, const char* pszTalentName);

// "m_vecVelocity = (m_vecTarget - m_vecStart) / m_flMotionTime" (SDK Vector::operator- / operator/, shared header) is
// still written "VectorCopy((m_vecTarget - m_vecStart) / m_flMotionTime, m_vecVelocity)" in the sources that include
// this file; VectorCopy is the same component-wise copy as the SDK Vector's operator=.
