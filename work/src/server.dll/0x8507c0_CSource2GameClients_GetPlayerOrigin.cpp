// src: RTTI (CSource2GameClients, server.dll:0x8507c0)
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/mathlib/vector.h"
#include "source2/server_entity_index_lookup.h"

extern Vector g_vecDefaultOrigin; // 0x12557a0

class COriginQueryEntity : public CBaseEntity {
public:
    Vector* GetAbsOriginRaw(Vector* pOut) {
        typedef Vector* (*FnV578)(COriginQueryEntity*, Vector*);
        return (*reinterpret_cast<FnV578* const*>(this))[0x578 / 8](this, pOut);
    }
};

class CSource2GameClients {
public:
    void GetPlayerOriginByIndex(CEntityIndex nIndex, Vector* pOutOrigin);
};

void CSource2GameClients::GetPlayerOriginByIndex(CEntityIndex nIndex, Vector* pOutOrigin) {
    CBaseEntity* pEnt = EntityByIndex(&g_pWorldEntitySystem->m_EntityList, nIndex);
    if (pEnt) {
        Vector vTmp;
        *pOutOrigin = *static_cast<COriginQueryEntity*>(pEnt)->GetAbsOriginRaw(&vTmp);
        return;
    }
    *pOutOrigin = g_vecDefaultOrigin;
}
