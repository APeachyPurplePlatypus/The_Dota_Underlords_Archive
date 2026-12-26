// game/shared/takedamageinfo.cpp
// src: public Source SDK 2013 CTakeDamageInfo::Init / Set
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "../../include/source2/entity_common.h"
#include "../../include/source2/mathlib/vector.h"

class CBaseEntity : public CEntityInstance {};
extern const Vector vec3_origin; // src: server.dll:0x12557a0

#include "../../include/source2/takedamageinfo_inlines.h"

// server.dll:0x96ae30
void CTakeDamageInfo::Set(CBaseEntity* pInflictor, CBaseEntity* pAttacker, float flDamage, int bitsDamageType, int iKillType) {
    Init(pInflictor, pAttacker, nullptr, vec3_origin, vec3_origin, vec3_origin, flDamage, bitsDamageType, iKillType);
}
