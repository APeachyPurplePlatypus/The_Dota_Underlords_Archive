// CBreakableProp: the functions that break a prop with itself as attacker. src: public Source SDK 2013 game/server/props.cpp
#define GAME_DLL
#include "source2/server_disable_motion.h"
#include "source2/server_entities.h"
#include "source2/entity_io.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/takedamageinfo_inlines.h"

// src: Source SDK public/mathlib/mathlib.h fpmin / fpmax
inline float fpmin(float a, float b) { return (a < b) ? a : b; }
inline float fpmax(float a, float b) { return (a > b) ? a : b; }

// src: expanded in all three functions below; the pieces get the motion type of the prop
inline void CBreakableProp::Break(CBaseEntity* pBreaker, const CTakeDamageInfo& info)
{
    Break(pBreaker, info, static_cast<int8_t>(EntityModelState(this)->m_nIdealMotionType));
}

// server.dll:0x70e100 (372 B)
void CBreakableProp::InputBreak(inputdata_t& inputdata)
{
    CTakeDamageInfo info;
    SetHandlePartsFromEntity(info.m_hAttacker, this);
    Break(static_cast<CBaseEntity*>(inputdata.pActivator), info);
}

// server.dll:0x70f540 (437 B)
void CBreakableProp::BreakThink()
{
    CTakeDamageInfo info;
    SetHandlePartsFromEntity(info.m_hAttacker, this);
    Break(EntityInstanceFromHandle(g_pEntityList, m_hBreaker), info);
}

// server.dll:0x70e3d0 (641 B): false when the prop broke
bool CBreakableProp::UpdateHealth(int iNewHealth, CBaseEntity* pActivator)
{
    if (iNewHealth != m_iHealth) {
        SetHealth(iNewHealth);
        if (GetMaxHealth() == 0)
            m_iMaxHealth = 1;

        const int nMaxHealth = GetMaxHealth();
        const float flRatio = fpmin(fpmax(static_cast<float>(m_iHealth) / static_cast<float>(nMaxHealth), 0.0f), 1.0f);
        static_cast<CEntityOutputTemplate<float>&>(m_OnHealthChanged).Set(flRatio, pActivator, this);
        if (m_iHealth <= 0) {
            CTakeDamageInfo info;
            SetHandlePartsFromEntity(info.m_hAttacker, this);
            Break(pActivator, info);
            return false;
        }
    }
    return true;
}
