// CRagdollManager: Activate (server.dll:0x92dbd0, 117 B) and InputSetMaxRagdollCount (0x92dc50, 123 B).
// src: public Source SDK 2013 game/server/ragdoll_manager.cpp; Activate is slot 9 of the RTTI vtable; the input is bound by the
//      data description (server.dll:0x7fa86)
// flags: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include "source2/server_ragdoll_manager.h"
#include "source2/entity_io.h"

// src: Source SDK variant_t::Int(): float and double values are truncated, anything else is read as an int
inline int VariantInt(const CVariant& value) {
    if (value.m_type == FIELD_FLOAT32)
        return (int)value.m_flValue;
    if (value.m_type == FIELD_FLOAT64)
        return (int)value.m_dValue;
    return value.m_nValue;
}

void CRagdollManager::Activate(int nActivateType) {
    CBaseEntity::Activate(nActivateType);
    UpdateCurrentMaxRagDollCount();
}

void CRagdollManager::InputSetMaxRagdollCount(inputdata_t& inputdata) {
    m_iMaxRagdollCount = VariantInt(inputdata.value);
    UpdateCurrentMaxRagDollCount();
}
