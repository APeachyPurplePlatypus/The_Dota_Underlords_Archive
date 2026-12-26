// src: RTTI CBaseEntity slot 67 (+0x218); public Source SDK game/server/baseentity.cpp CBaseEntity::UpdateTransmitState
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_transmit_state.h"

// server.dll:0x3a40a0
uint32_t CBaseEntity::UpdateTransmitState() {
    const int nNoDrawBit = 5;             // public Source SDK EF_NODRAW (0x020)
    const int nTransmitNoDrawBit = 10;    // guess: name; an effect that keeps a hidden entity transmitted
    const int nForceCheckTransmitBit = 7; // public Source SDK EFL_FORCE_CHECK_TRANSMIT (1 << 7)

    if (IsWorld())
        return SetTransmitState(this, FL_EDICT_ALWAYS);

    // A parent of something else is sent even when it is hidden, or its child has no origin on the client.
    if (IsBitSet(m_fEffects, nNoDrawBit) && !FirstMoveChild(this) && !IsBitSet(m_fEffects, nTransmitNoDrawBit))
        return SetTransmitState(this, FL_EDICT_DONTSEND);

    if (!IsBitSet(m_iEFlags, nForceCheckTransmitBit)) {
        if (!GetSkeletonModel(this))
            return SetTransmitState(this, FL_EDICT_DONTSEND);
    }

    return SetTransmitState(this, FL_EDICT_PVSCHECK);
}
