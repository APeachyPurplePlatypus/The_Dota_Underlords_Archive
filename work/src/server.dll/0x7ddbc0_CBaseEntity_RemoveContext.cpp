// src: RTTI .?AVCBaseEntity@@ slot 87; Source SDK game/server/baseentity.cpp CBaseEntity::RemoveContext.
#include "source2/server_response_context.h"
#include <string.h>

// src: public Source SDK game/server/util.h
inline bool FStrEq(const char* pszA, const char* pszB) {
    return pszA == pszB || strcmp(pszA, pszB) == 0;
}

// src: public Source SDK CBaseEntity::GetContextName and FindContextByName (free functions here)
inline const char* GetContextName(CBaseEntity* pEntity, int nIndex) {
    if (nIndex < 0 || nIndex >= EntityContexts(pEntity).Count())
        return "";
    const char* pszName = EntityContexts(pEntity)[nIndex].m_iszName.m_pString;
    return pszName ? pszName : "";
}
inline int FindContextByName(CBaseEntity* pEntity, const char* pszName) {
    int nCount = EntityContexts(pEntity).Count();
    for (int i = 0; i < nCount; i++) {
        if (FStrEq(pszName, GetContextName(pEntity, i)))
            return i;
    }
    return -1;
}

// server.dll:0x7ddbc0 (268 B)
void CBaseEntity::RemoveContext(const char* pszContextName) {
    int nIndex = FindContextByName(this, pszContextName);
    if (nIndex != -1)
        EntityContexts(this).Remove(nIndex);
}
