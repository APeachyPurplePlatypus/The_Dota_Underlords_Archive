// CEntityClass: input and output lists of a class, by pooled name
// src: server.dll:0xb312a0 (inputs), 0xb31490 (outputs), 0xb31170 (call of one input),
//      0xb31700 (fills and sorts both lists); public Source 2 SDK
//      entity2/entityclass.h (ClassInputInfo_t, ClassOutputInfo_t, m_classInputInfos, m_classOutputInfos)

#define SOURCE2_UTLSYMBOLLARGE_USER_COPY
#include "source2/entity_common.h"
#include "source2/entity_class_inputs.h"

int CEntityClass::FindInput(const CUtlSymbolLarge& name) const {
    const intptr_t nName = reinterpret_cast<intptr_t>(name.m_pString);
    const CUtlVector<ClassInputInfo_t>& list = m_classInputInfos;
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

void CEntityClass::AddInputs(EntityClassInit::EntInput_t* pInputs, int nCount, int nReserved) {
    m_classInputInfos.EnsureCapacity(m_classInputInfos.Count() + nCount);
    for (int i = 0; i < nCount; i++) {
        ClassInputInfo_t info;
        info.m_Name = g_pEntitySystem->AllocPooledString(pInputs[i].m_pszName);
        info.m_pInput = &pInputs[i];
        if (m_classInputInfos.Find(info) < 0) {
            m_classInputInfos.AddToTail(info);
        }
    }
}

void CEntityClass::AddOutputs(EntityClassInit::EntOutput_t* pOutputs, int nCount, int nReserved) {
    m_classOutputInfos.EnsureCapacity(m_classOutputInfos.Count() + nCount);
    for (int i = 0; i < nCount; i++) {
        ClassOutputInfo_t info;
        info.m_Name = g_pEntitySystem->AllocPooledString(pOutputs[i].m_pszName);
        info.m_pOutput = &pOutputs[i];
        if (m_classOutputInfos.Find(info) < 0) {
            m_classOutputInfos.AddToTail(info);
        }
    }
}

int CEntityClass::AcceptInput(CEntityInstance* pEntity, CUtlSymbolLarge name, CEntityInstance* pCaller,
                              void* pContext, const CVariant* pValue, int nOutputID) const {
    int nInput = FindInput(name);
    if (nInput >= 0) {
        const EntityClassInit::EntInput_t* pInput = m_classInputInfos[nInput].m_pInput;
        pInput->m_pfnInvoke(&static_cast<const CUtlAbstractDelegate&>(pInput->BindTo(pEntity)),
                            pCaller, pContext, pEntity, nOutputID, pInput->m_pDescription, pValue);
        return 2;
    }
    if (const CEntityClass* pBase = GetBaseClass()) {
        return pBase->AcceptInput(pEntity, name, pCaller, pContext, pValue, nOutputID);
    }
    return 0;
}

// Orders both lists by the address of the pooled name; server.dll:0xb33680. guess: name
template <class T>
static int __cdecl CompareByName(const T* pLeft, const T* pRight) {
    if (reinterpret_cast<intptr_t>(pLeft->m_Name.m_pString) < reinterpret_cast<intptr_t>(pRight->m_Name.m_pString)) {
        return -1;
    }
    return pLeft->m_Name != pRight->m_Name;
}

void CEntityClass::InitInputsAndOutputs() {
    EntityClassInit::EntOutput_t* pOutputs = m_pOutputs;
    int nOutputCount = m_nOutputCount;
    AddInputs(m_pInputs, m_nInputCount, -1);
    AddOutputs(pOutputs, nOutputCount, -1);
    AddOutputs(GetSubTableOutputs(), m_SubTableCounts.m_nOutputCount, -1);
    m_classInputInfos.Sort(CompareByName<ClassInputInfo_t>);
    m_classOutputInfos.Sort(CompareByName<ClassOutputInfo_t>);
}
