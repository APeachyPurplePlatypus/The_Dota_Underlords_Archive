// src: public Source SDK game/server/bmodels.cpp CFuncRotating::Blocked.
#include "source2/server_func_rotating.h"
#include "source2/server_entity_take_damage.h"
#include "source2/takedamageinfo_inlines.h"

// server.dll:0x7f9830 (238 B)
// Purpose: An entity has blocked the brush
void CFuncRotating::Blocked(CBaseEntity* pOther) {
    pOther->TakeDamage(CTakeDamageInfo(this, this, m_flBlockDamage, DMG_CRUSH));
}
