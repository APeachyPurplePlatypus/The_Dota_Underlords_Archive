// game/shared/econ/attribute_manager.cpp
// src: RTTI CAttributeManager (vtable server.dll:0xf9ae80 slot 9); body = public TF2 SDK CAttributeManager::ApplyAttributeFloatWrapper
#define GAME_DLL
#define SOURCE2_UTLSYMBOLLARGE_USER_COPY // the symbol parameter is passed by reference
#include "source2/server_attribute_manager.h"

// server.dll:0x9940e0, client.dll:0x8dcae0 (488 B)
float CAttributeManager::ApplyAttributeFloatWrapper(float flValue, CBaseEntity* pInitiator, CUtlSymbolLarge iszAttribHook,
                                                    CUtlVector<CBaseEntity*>* pItemList) {
    int iCount = m_CachedResults.Count();
    for (int i = iCount - 1; i >= 0; i--) {
        if (m_CachedResults[i].iAttribHook == iszAttribHook) {
            if (m_CachedResults[i].flIn == flValue)
                return m_CachedResults[i].flOut;
            // Known hook, other input value: the entry is stale.
            m_CachedResults.Remove(i);
            break;
        }
    }
    float flResult = ApplyAttributeFloat(flValue, pInitiator, iszAttribHook, pItemList);
    int iIndex = m_CachedResults.AddToTail();
    m_CachedResults[iIndex].flIn = flValue;
    m_CachedResults[iIndex].flOut = flResult;
    m_CachedResults[iIndex].iAttribHook = iszAttribHook;
    return flResult;
}
