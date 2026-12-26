// src: RTTI CPointValueRemapper; str "SetMomentumType", "SetSnapValue", "SetDisengageistance" (input table at server.dll:0x90b110)
// String-parsed numeric inputs: the value text goes through atoi/atof and the networked field is set.
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w165_point_value_remapper.h"

// server.dll:0x910a10
void CPointValueRemapper::InputSetMomentumType(CBaseEntity* pActivator, CBaseEntity* pCaller, int nOutputID, const CVariant& value) {
    m_nMomentumType = atoi(VariantString(value));
}

// server.dll:0x910b50
void CPointValueRemapper::InputSetSnapValue(CBaseEntity* pActivator, CBaseEntity* pCaller, int nOutputID, const CVariant& value) {
    m_flSnapValue = (float)atof(VariantString(value));
}

// server.dll:0x910cb0
void CPointValueRemapper::InputSetDisengageDistance(CBaseEntity* pActivator, CBaseEntity* pCaller, int nOutputID, const CVariant& value) {
    m_flDisengageDistance = (float)atof(VariantString(value));
}
