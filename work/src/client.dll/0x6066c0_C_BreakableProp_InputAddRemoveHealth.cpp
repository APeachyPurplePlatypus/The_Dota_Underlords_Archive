// src: C_BreakableProp data description client.dll:0x603c10 ("AddHealth", "RemoveHealth"); public Source SDK game/server/props.cpp
#include "../../include/source2/client_props.h"
#include "../../include/source2/entity_io.h"

static inline int InputValueInt(const CVariantBase<>& value) {
    if (value.m_type == FIELD_FLOAT32)
        return (int)value.m_flValue;
    if (value.m_type == FIELD_FLOAT64)
        return (int)value.m_dValue;
    return value.m_nValue;
}

// client.dll:0x6066c0 (92 B)
void C_BreakableProp::InputAddHealth(inputdata_t& inputdata) {
    UpdateHealth(InputValueInt(inputdata.value) + GetHealth(), inputdata.pActivator);
}

// client.dll:0x606720 (93 B)
void C_BreakableProp::InputRemoveHealth(inputdata_t& inputdata) {
    int nAmount = InputValueInt(inputdata.value);
    UpdateHealth(GetHealth() - nAmount, inputdata.pActivator);
}
