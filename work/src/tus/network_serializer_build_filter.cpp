// src: RTTI (.?AVCNetworkSerializerBindingBuildFilter@@);
//      str "Component %s illegally specified INT_MIN as its priority!\n";
//      imp:tier0.dll!AssertMsg_ConditionFailed;
//      disasm server.dll:0xb3e160 & client.dll:0xa6f8d0 (155 B, 45 insns, 2-DLL twin = 310 B).
// Canonical recipe: area=engine (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/network_serializer_build_filter.h"

int32_t CNetworkSerializerBindingBuildFilter::GetComponentPriority(CNetSerSchemaDesc* pDesc) {
    const char* pszName = pDesc->m_pszName;
    const char* pszLookup = (pszName[0] == 'C') ? (pszName + 1) : pszName;
    CNetSerCompPriority* pComp = g_pNetSerEntitySys->FindComponentByName(pszLookup);
    if (!pComp) {
        if (pDesc->m_bHasBase && pDesc->m_pBaseLink->m_pBase) {
            return GetComponentPriority(pDesc->m_pBaseLink->m_pBase);
        }
        return static_cast<int32_t>(0x80000000u);
    }
    int32_t nPriority = pComp->m_nPriority;
    if (nPriority == static_cast<int32_t>(0x80000000u)) {
        if (AssertMsg_ConditionFailed(&g_NetSerAssertInfo, "Component %s illegally specified INT_MIN as its priority!\n", pDesc->m_pszName)) {
            __debugbreak();
        }
    }
    return nPriority;
}
