// src: RTTI CPointValueRemapper; str "SetMomentumModifier", "SetEngageDistance" (input table at server.dll:0x90b110)
// String-parsed float inputs: the value text goes through atof and the networked field is set
// (siblings 0x910a10/0x910b50/0x910cb0 in 0x910a10_CPointValueRemapper_StringInputs.cpp).
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w165_point_value_remapper.h"

// server.dll:0x910aa0
void CPointValueRemapper::InputSetMomentumModifier(CBaseEntity* pActivator, CBaseEntity* pCaller, int nOutputID, const CVariant& value) {
    m_flMomentumModifier = (float)atof(VariantString(value));
}

// server.dll:0x910c00
void CPointValueRemapper::InputSetEngageDistance(CBaseEntity* pActivator, CBaseEntity* pCaller, int nOutputID, const CVariant& value) {
    m_flEngageDistance = (float)atof(VariantString(value));
}
