// CEntityClass: the output object of an instance, by name
// src: server.dll:0xb32960, client.dll:0xa60270; public Source 2 SDK entity2/entityclass.h (m_classOutputInfos)
#define SOURCE2_UTLSYMBOLLARGE_USER_COPY
#include "source2/entity_common.h"
#include "source2/entity_class_inputs.h"

class CEntityIOOutput;

static int FindOutputInfo(const CUtlVector<CEntityClass::ClassOutputInfo_t>& list, const CUtlSymbolLarge& name) {
    const intptr_t nName = reinterpret_cast<intptr_t>(name.m_pString);
    int nLow = 0;
    int nHigh = list.Count() - 1;
    while (nLow <= nHigh) {
        int nMid = (nLow + nHigh) >> 1;
        if (reinterpret_cast<intptr_t>(list[nMid].m_Name.m_pString) < nName) {
            nLow = nMid + 1;
        } else if (reinterpret_cast<intptr_t>(list[nMid].m_Name.m_pString) > nName) {
            nHigh = nMid - 1;
        } else {
            return nMid;
        }
    }
    return -1;
}

// guess: name. Looks in the class and then in its base classes.
CEntityIOOutput* FindClassOutput(const CEntityClass* pClass, const char* pszName, CEntityInstance* pInstance) {
    int nOutput = FindOutputInfo(pClass->m_classOutputInfos, g_pEntitySystem->AllocPooledString(pszName));
    if (nOutput >= 0) {
        const EntityClassInit::EntOutput_t* pOutput = pClass->m_classOutputInfos[nOutput].m_pOutput;
        return reinterpret_cast<CEntityIOOutput*>(reinterpret_cast<char*>(pInstance) + pOutput->m_nOffset);
    }
    if (const CEntityClass* pBase = pClass->GetBaseClass()) {
        return FindClassOutput(pBase, pszName, pInstance);
    }
    return nullptr;
}
