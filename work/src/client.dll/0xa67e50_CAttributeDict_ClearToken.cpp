// src: guess - clear attribute entry by string token on entity CAttributeDict (client.dll:0xa67e50, server.dll:0xb18d50)
#include "source2/interfaces/istringtokensystem.h"
#include "source2/saverestore_ops_p20.h"

extern void AttributeDict_SetEntry(CAttributeDict* pDict, uint32_t nHash, int32_t nVal, int32_t nFlags); // src: client.dll:0x5ddf50 / server.dll:0x435f10

struct CEntityAttrHolder {
    void* m_pVTable;               // +0x00
    void* m_pContext;              // +0x08
    CAttrDictEntityOwner* m_pOwner; // +0x10

    // src: guess - resolve string token, lazily create CAttributeDict, and tail-call set/clear entry
    void ClearAttributeByName(const char* pszName) {
        CUtlStringToken token = MakeStringToken(pszName);
        CAttrDictEntityOwner* pOwner = m_pOwner;
        if (!pOwner->m_pAttrDict) {
            pOwner->m_pAttrDict = new CAttributeDict();
        }
        AttributeDict_SetEntry(pOwner->m_pAttrDict, token.m_nHashCode, 0, 0);
    }
};

void CEntityAttrHolder_ClearAttributeByName(CEntityAttrHolder* pHolder, const char* pszName) {
    pHolder->ClearAttributeByName(pszName);
}
