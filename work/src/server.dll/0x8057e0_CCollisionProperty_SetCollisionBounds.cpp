// src: public Source SDK game/shared/collisionproperty.cpp CCollisionProperty::SetCollisionBounds, MarkSurroundingBoundsDirty; networkvar.h
#define GAME_DLL
#include "source2/collision_property_inlines.h"
#include "source2/networkvar_plain_member.h"

bool operator==(const Vector& a, const Vector& b); // src: server.dll:0x0a3960

// src: public Source SDK networkvar.h CNetworkVarBase::operator==, which takes the value by copy
inline bool NetworkVarEquals(const Vector& var, const Vector val) { return var == val; }

NETWORK_VAR_CHANGER(CCollisionProperty, m_vecMins)
NETWORK_VAR_CHANGER(CCollisionProperty, m_vecMaxs)

// src: public Source SDK networkvar.h CNetworkVectorBase::operator=, which takes the vector by reference
template <class Changer>
inline const Vector& SetNetworkVector(Vector& var, const Vector& val) {
    if (var != val) {
        Changer::NetworkStateChanged(&var);
        var = val;
    }
    return var;
}

inline void CCollisionProperty::MarkSurroundingBoundsDirty() {
    CBaseEntity* pOuter = static_cast<CBaseEntity*>(m_pOuter);
    // don't bother with the world
    if (pOuter->IsWorld())
        return;

    static_cast<CBaseEntity*>(m_pOuter)->m_iEFlags |= EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS;
    MarkPartitionHandleDirty();
    static_cast<CBaseEntity*>(m_pOuter)->m_NetworkTransmitComponent.m_nTransmitFlags |= 0x60; // public Source SDK CServerNetworkProperty::MarkPVSInformationDirty
}

// server.dll:0x8057e0 (355 B)
void CCollisionProperty::SetCollisionBounds(const Vector& mins, const Vector& maxs) {
    if (NetworkVarEquals(m_vecMins, mins) && NetworkVarEquals(m_vecMaxs, maxs))
        return;

    SetNetworkVector<CCollisionProperty_NetworkVar_m_vecMins>(m_vecMins, mins);
    SetNetworkVector<CCollisionProperty_NetworkVar_m_vecMaxs>(m_vecMaxs, maxs);

    Vector vecSize;
    VectorSubtract(m_vecMaxs, m_vecMins, vecSize);
    m_flRadius = vecSize.Length() * 0.5f;

    MarkSurroundingBoundsDirty();
}
