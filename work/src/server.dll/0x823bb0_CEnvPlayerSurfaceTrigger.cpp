#include "source2/server_entities.h"

// src: schema - server.dll CEnvPlayerSurfaceTrigger derives from CPointEntity.
class CEnvPlayerSurfaceTrigger : public CPointEntity {
public:
    void OnRestore() override;
};

using SurfaceHandle = CHandle<CEnvPlayerSurfaceTrigger>;
// noinline: both paths call the separate AddToTail body at server.dll:0x8269f0.
template __declspec(noinline) int CUtlVector<SurfaceHandle>::AddToTail(const SurfaceHandle&);

static CUtlVector<SurfaceHandle> g_PlayerSurfaceTriggers;

// src: guess - GetRefEHandle with the identity flag subtracted from the serial.
static SurfaceHandle SurfaceTriggerHandle(const CEnvPlayerSurfaceTrigger* trigger) {
    if (!trigger || !trigger->m_pEntity)
        return SurfaceHandle();

    const CEntityIdentity* identity = trigger->m_pEntity;
    const uint32_t handle = identity->m_EHandle;
    const int32_t serial = static_cast<int32_t>(handle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS)
                         - static_cast<int32_t>(identity->m_flags & 1u);
    const uint32_t entry = handle == CBaseHandle::INVALID_EHANDLE_INDEX
        ? CBaseHandle::ENT_ENTRY_MASK : (handle & CBaseHandle::ENT_ENTRY_MASK);
    return SurfaceHandle(CEntityHandle((static_cast<uint32_t>(serial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | entry));
}

// src: guess - register this surface trigger after the base slot 17 handler.
void CEnvPlayerSurfaceTrigger::OnRestore() {
    CPointEntity::OnRestore();
    g_PlayerSurfaceTriggers.AddToTail(SurfaceTriggerHandle(this));
}
