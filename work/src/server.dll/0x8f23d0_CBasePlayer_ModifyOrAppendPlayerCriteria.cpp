// src: RTTI (.?AVCBasePlayer@@, server.dll:0x8f23d0, 514 B);
//      str ("playerhealth", "playerhealthfrac", "playerweapon", "playeractivity", "playerspeed", "none", "ACT_INVALID");
//      public Source SDK player.cpp CBasePlayer::ModifyOrAppendPlayerCriteria.

#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/tier1_rr2_p19.h"
#include "source2/navlib_volumes.h"

extern char* UTIL_VarArgs(const char* format, ...); // src: server.dll:0x98b7e0

enum { EFL_DIRTY_ABSVELOCITY = 1 << 12 }; // public Source SDK const.h

inline const char* ActivityList_NameForIndex(int nActivityIndex) {
    if (!g_pActivityList)
        return nullptr;
    return g_pActivityList->GetName(nActivityIndex);
}

inline const Vector& EntityAbsVelocity(CBaseEntity* pEntity) {
    const bool bDirty = (pEntity->m_iEFlags & EFL_DIRTY_ABSVELOCITY) != 0;
    if (bDirty)
        pEntity->CalcAbsoluteVelocity();
    return pEntity->m_vecAbsVelocity;
}

void CBasePlayer::ModifyOrAppendPlayerCriteria(CResponseCriteriaSet& set) {
    set.AppendCriteria("playerhealth", UTIL_VarArgs("%i", m_iHealth), 1.0f);

    float flHealthFrac = 0.0f;
    if (GetMaxHealth() > 0) {
        flHealthFrac = static_cast<float>(m_iHealth) / static_cast<float>(GetMaxHealth());
    }
    set.AppendCriteria("playerhealthfrac", UTIL_VarArgs("%.3f", flHealthFrac), 1.0f);

    CBaseCombatWeapon* pWeapon = GetActiveWeapon();
    set.AppendCriteria("playerweapon", pWeapon ? pWeapon->m_pEntity->GetClassname() : "none", 1.0f);

    const char* pszActivity = ActivityList_NameForIndex(static_cast<int>(m_Activity));
    set.AppendCriteria("playeractivity", pszActivity ? pszActivity : "ACT_INVALID", 1.0f);

    float flSpeed = EntityAbsVelocity(this).Length();
    set.AppendCriteria("playerspeed", UTIL_VarArgs("%.3f", flSpeed), 1.0f);
}
