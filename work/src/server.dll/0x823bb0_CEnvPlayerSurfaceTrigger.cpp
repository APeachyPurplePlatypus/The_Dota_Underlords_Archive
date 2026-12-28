// src: public Source SDK game/server/env_player_surface_trigger.cpp (Spawn, OnRestore).
#include "source2/server_entities.h"
#include "source2/server_entity_motion.h"
#include "source2/server_point_entity_spawn.h"
#include "source2/server_step_simulation.h" // MoveType_t

// src: schema - server.dll CEnvPlayerSurfaceTrigger derives from CPointEntity; first three fields.
class CEnvPlayerSurfaceTrigger : public CPointEntity {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7
    void OnRestore() override;

    int m_iTargetGameMaterial;  // +0x440
    int m_iCurrentGameMaterial; // +0x444
    bool m_bDisabled;           // +0x448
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

// server.dll:0x823a90 (280 B)
void CEnvPlayerSurfaceTrigger::Spawn(const CEntityKeyValues* pKeyValues) {
    PointEntity_Spawn(this, pKeyValues);
    EntitySetMoveType(this, MOVETYPE_NONE, 0);

    m_iCurrentGameMaterial = 0;
    m_bDisabled = false;

    g_PlayerSurfaceTriggers.AddToTail(SurfaceTriggerHandle(this));
}

// src: guess - register this surface trigger after the base slot 17 handler.
void CEnvPlayerSurfaceTrigger::OnRestore() {
    CPointEntity::OnRestore();
    g_PlayerSurfaceTriggers.AddToTail(SurfaceTriggerHandle(this));
}
