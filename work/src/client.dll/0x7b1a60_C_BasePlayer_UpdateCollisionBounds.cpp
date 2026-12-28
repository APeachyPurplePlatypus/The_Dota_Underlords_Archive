// Link-time (/GL) group: the link expands CCollisionProperty::SetCollisionBounds at both calls; a plain object keeps the calls.
// src: RTTI .?AVC_BasePlayer@@ (slot 378); public Source SDK player_shared.cpp (UpdateCollisionBounds), collisionproperty.cpp
//      (SetCollisionBounds) and networkvar.h (CNetworkVarBase)
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_gamemovement.h"

static const int FL_DUCKING = 1 << 1; // src: public SDK const.h

void CollisionProp_OnUpdateOBB(CCollisionProperty* pProp); // client.dll:0x832980
bool operator==(const Vector& a, const Vector& b);         // client.dll:0x08f040

// src: public SDK networkvar.h, CNetworkVarBase::operator== takes the other value by copy
static inline bool IsNetworkVarEqual(const Vector& member, Vector value) { return member == value; }

// src: public SDK networkvar.h, CNetworkVarBase::Set writes only on change
static inline void SetNetworkVar(Vector& member, const Vector& value) {
    if (member != value)
        member = value;
}

void CCollisionProperty::SetCollisionBounds(const Vector& mins, const Vector& maxs) {
    if (IsNetworkVarEqual(m_vecMins, mins) && IsNetworkVarEqual(m_vecMaxs, maxs))
        return;

    SetNetworkVar(m_vecMins, mins);
    SetNetworkVar(m_vecMaxs, maxs);
    CollisionProp_OnUpdateOBB(this);
}

// client.dll:0x7b1a60 (479 B)
void C_BasePlayer::UpdateCollisionBounds() {
    if (GetFlags() & FL_DUCKING)
        m_Collision.SetCollisionBounds(VEC_DUCK_HULL_MIN, VEC_DUCK_HULL_MAX);
    else
        m_Collision.SetCollisionBounds(VEC_HULL_MIN, VEC_HULL_MAX);
}
