// src: guess - CEntityClass pooled string re-interning and re-sorting for designer name, inputs, and outputs
// server.dll:0xb33870 (503 B), twin: client.dll

#define SOURCE2_UTLSYMBOLLARGE_USER_COPY
#include "source2/entity_common.h"
#include "source2/entity_class_inputs.h"

template <class T>
static int __cdecl CompareByName(const T* pLeft, const T* pRight) {
    if (reinterpret_cast<intptr_t>(pLeft->m_Name.m_pString) < reinterpret_cast<intptr_t>(pRight->m_Name.m_pString)) {
        return -1;
    }
    return pLeft->m_Name != pRight->m_Name;
}

void CEntityClass_ReallocPooledStrings(CEntityClass* pClass) {
    pClass->m_designerName = g_pEntitySystem->AllocPooledString(pClass->m_pClassInfo->m_pszDesignerName);

    int nInputs = pClass->m_classInputInfos.Count();
    for (int i = 0; i < nInputs; ++i) {
        const char* pszName = pClass->m_classInputInfos[i].m_pInput->m_pszName;
        pClass->m_classInputInfos[i].m_Name = g_pEntitySystem->AllocPooledString(pszName);
    }
    pClass->m_classInputInfos.Sort(CompareByName<CEntityClass::ClassInputInfo_t>);

    int nOutputs = pClass->m_classOutputInfos.Count();
    for (int i = 0; i < nOutputs; ++i) {
        const char* pszName = pClass->m_classOutputInfos[i].m_pOutput->m_pszName;
        pClass->m_classOutputInfos[i].m_Name = g_pEntitySystem->AllocPooledString(pszName);
    }
    pClass->m_classOutputInfos.Sort(CompareByName<CEntityClass::ClassOutputInfo_t>);
}
