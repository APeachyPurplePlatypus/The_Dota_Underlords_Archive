#pragma once
// CCollisionProperty::SetCollisionBounds on the client, where it writes no scaled bounds and reports no network change.
// src: public Source SDK collisionproperty.cpp (name), networkvar.h (CNetworkVarBase::operator== and Set);
//      expanded in client.dll:0x5ffeb0, 0x7b1a60 and 0x7b6fc0, no copy of its own in the module.

#include "client_entities.h"
#include "mathlib/vector_compare.h"

void CollisionProp_OnUpdateOBB(CCollisionProperty* pProp); // src: client.dll:0x832980

// public SDK networkvar.h: the comparison with a networked member converts the other side to a copy, "(Type)val".
inline bool IsNetworkVarEqual(const Vector& member, const Vector& value)
{
    return member == (Vector)value;
}

// public SDK networkvar.h, CNetworkVarBase::Set: it writes only a changed value.
inline void SetNetworkVar(Vector& member, const Vector& value)
{
    if (member != value)
        member = value;
}

inline void CCollisionProperty::SetCollisionBounds(const Vector& mins, const Vector& maxs)
{
    if (IsNetworkVarEqual(m_vecMins, mins) && IsNetworkVarEqual(m_vecMaxs, maxs))
        return;

    SetNetworkVar(m_vecMins, mins);
    SetNetworkVar(m_vecMaxs, maxs);
    CollisionProp_OnUpdateOBB(this);
}
