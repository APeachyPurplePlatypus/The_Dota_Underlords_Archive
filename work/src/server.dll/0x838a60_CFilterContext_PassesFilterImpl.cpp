// src: RTTI .?AVCFilterContext@@ slot 210; Source SDK game/server/filters.cpp CFilterContext::PassesFilterImpl.
#include "source2/server_filter_context.h"
#include "source2/server_response_context.h"
#include <stdlib.h>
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

// src: public Source SDK CBaseEntity::GetContextValue
inline const char* GetContextValue(CBaseEntity* pEntity, int nIndex) {
    if (nIndex < 0 || nIndex >= EntityContexts(pEntity).Count())
        return "";
    const char* pszValue = EntityContexts(pEntity)[nIndex].m_iszValue.m_pString;
    return pszValue ? pszValue : "";
}

// server.dll:0x838a60 (251 B)
bool CFilterContext::PassesFilterImpl(CBaseEntity* pCaller, CBaseEntity* pEntity) {
    const char* pszContext = m_iFilterContext.m_pString ? m_iFilterContext.m_pString : "";
    int nIndex = FindContextByName(pEntity, pszContext);
    if (nIndex != -1 && atoi(GetContextValue(pEntity, nIndex)) > 0)
        return true;
    return false;
}
