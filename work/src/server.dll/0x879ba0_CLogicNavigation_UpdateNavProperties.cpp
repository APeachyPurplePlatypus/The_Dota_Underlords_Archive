// src: RTTI (.?AVCLogicNavigation@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CLogicNavigation 0x450 [2 fields], base CLogicalEntity 0x440);
//      public Source SDK game/server/logic_navigation.cpp (CLogicNavigation::TurnOn / UpdateNavProperties).

#include <float.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/server_entity_name_search.h"
#include "source2/networkvar.h"

namespace {

struct CBaseEntity_NetworkVar_m_flNavIgnoreUntilTime {
    static void NetworkStateChanged(void* pVar) {
        NetworkVarStateChanged<CBaseEntity>(pVar, offsetof(CBaseEntity, m_flNavIgnoreUntilTime), ChangeAccessorFieldPathIndex_t());
    }
};

using CNavIgnoreNetVar = CNetworkVariableBase<float, CBaseEntity_NetworkVar_m_flNavIgnoreUntilTime>;

inline CNavIgnoreNetVar& GetNavIgnoreNetVar(CBaseEntity* pEntity) {
    return *reinterpret_cast<CNavIgnoreNetVar*>(&pEntity->m_flNavIgnoreUntilTime);
}

inline void SetEntityNavIgnore(CBaseEntity* pEntity, float flDuration = FLT_MAX) {
    float flUntil = (flDuration == FLT_MAX) ? FLT_MAX : (gpGlobals->m_flCurTime + flDuration);
    if (flUntil > pEntity->m_flNavIgnoreUntilTime) {
        GetNavIgnoreNetVar(pEntity).Set(flUntil);
    }
}

inline void ClearEntityNavIgnore(CBaseEntity* pEntity) {
    GetNavIgnoreNetVar(pEntity).Set(0.0f);
}

} // namespace

class CLogicNavigation : public CLogicalEntity, public IEntityListener {
public:
    void UpdateNavProperties(); // src: server.dll:0x879ba0 (315 B); guess: name (public SDK logic_navigation.cpp)

    bool m_isOn;           // +0x448
    int32_t m_navProperty; // +0x44c
};
static_assert(offsetof(CLogicNavigation, m_isOn) == 0x448, "CLogicNavigation::m_isOn");
static_assert(offsetof(CLogicNavigation, m_navProperty) == 0x44c, "CLogicNavigation::m_navProperty");
static_assert(sizeof(CLogicNavigation) == 0x450, "CLogicNavigation size");

// server.dll:0x879ba0 (315 B)
void CLogicNavigation::UpdateNavProperties() {
    CBaseEntity* pTarget = nullptr;
    while ((pTarget = FindEntityByName(pTarget, m_target.String(), this)) != nullptr) {
        if (m_isOn) {
            if ((m_navProperty & 1) != 0) {
                SetEntityNavIgnore(pTarget);
            }
        } else {
            if ((m_navProperty & 1) != 0) {
                ClearEntityNavIgnore(pTarget);
            }
        }
    }
}
