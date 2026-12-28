// src: RTTI .?AVCPhysBox@@ slot 115; public Source SDK game/server/physobj.cpp CPhysBox::Use.
#include "source2/server_phys_box.h"

// public Source SDK physobj.h names; the bits are the shipped ones
const int SF_PHYSBOX_NEVER_PICK_UP = 1 << 18;
const int SF_PHYSBOX_ENABLE_PICKUP_OUTPUT = 1 << 19;

static inline int VariantToInt(const CVariant& value) {
    if (value.m_type == FIELD_FLOAT32)
        return static_cast<int>(value.m_flValue);
    if (value.m_type == FIELD_FLOAT64)
        return static_cast<int>(value.m_dValue);
    return value.m_nValue;
}

// server.dll:0x8d09e0 (236 B)
void CPhysBox::UseInput(void* pInputData) {
    const inputdata_t& inputdata = *static_cast<const inputdata_t*>(pInputData);
    CBaseEntity* pActivator = static_cast<CBaseEntity*>(inputdata.pActivator);
    if (!pActivator || !pActivator->IsPlayer())
        return;

    if (HasSpawnFlags(SF_PHYSBOX_ENABLE_PICKUP_OUTPUT))
        m_OnPlayerUse.FireOutput(this, this);

    if (!HasSpawnFlags(SF_PHYSBOX_NEVER_PICK_UP)) {
        int nValue = static_cast<fieldtype_t>(inputdata.value.m_type) == FIELD_INT32 ? VariantToInt(inputdata.value) : 0;
        static_cast<CBasePlayer*>(pActivator)->PickupObject(this, true, nValue);
    }
}
