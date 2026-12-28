// src: RTTI .?AVCPhysicsProp@@ slot 115; public Source SDK game/server/props.cpp CPhysicsProp::Use; str "vr_pickup_ignore_mass_and_size".
#include "source2/server_convar_ref.h"
#include "source2/server_entities.h"

const uint8_t MOVETYPE_LADDER = 9; // public Source SDK const.h
// public Source SDK props.cpp names; the bits are the shipped ones
const int SF_PHYSPROP_ENABLE_PICKUP_OUTPUT = 1 << 8;
const int SF_PHYSPROP_ALWAYS_PICK_UP = 1 << 20;

static inline int VariantToInt(const CVariant& value) {
    if (value.m_type == FIELD_FLOAT32)
        return static_cast<int>(value.m_flValue);
    if (value.m_type == FIELD_FLOAT64)
        return static_cast<int>(value.m_dValue);
    return value.m_nValue;
}

static inline bool HasSpawnFlags(const CBaseEntity* pEntity, uint32_t nFlags) {
    return (pEntity->m_spawnflags & nFlags) != 0;
}

// server.dll:0x926ae0 (366 B)
void CPhysicsProp::UseInput(void* pInputData) {
    const inputdata_t& inputdata = *static_cast<const inputdata_t*>(pInputData);
    CBaseEntity* pActivator = static_cast<CBaseEntity*>(inputdata.pActivator);
    if (!pActivator || !pActivator->IsPlayer() || pActivator->m_MoveType == MOVETYPE_LADDER)
        return;

    if (HasSpawnFlags(this, SF_PHYSPROP_ENABLE_PICKUP_OUTPUT))
        m_OnPlayerUse.FireOutput(this, this);

    int nValue = static_cast<fieldtype_t>(inputdata.value.m_type) == FIELD_INT32 ? VariantToInt(inputdata.value) : 0;

    static ConVarRef vr_pickup_ignore_mass_and_size("vr_pickup_ignore_mass_and_size");
    bool bLimitMassAndSize = !HasSpawnFlags(this, SF_PHYSPROP_ALWAYS_PICK_UP) && !vr_pickup_ignore_mass_and_size.GetBool();
    static_cast<CBasePlayer*>(pActivator)->PickupObject(this, bLimitMassAndSize, nValue);
}
