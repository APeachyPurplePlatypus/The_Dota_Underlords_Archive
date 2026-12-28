// src: client.dll:0xbc38d0 (675 B)
// CParticleProperty::Create(CWeakHandle<InfoForResourceTypeIParticleSystemDefinition>, ...)

#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib/vector.h"
#include "source2/resource_strong_handle.h"
#include "source2/resource_name_info.h"
#include "source2/particleslib.h"
#include "source2/particleslib_prop.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

CNewParticleEffect* CParticleProperty::Create(
    CWeakHandle<InfoForResourceTypeIParticleSystemDefinition> hDef,
    int eAttachType,
    bool bAutoDestroy,
    int nAttachmentPoint,
    Vector vOriginOffset,
    void* pOwnerOverride) {
    CStrongHandle<InfoForResourceTypeIParticleSystemDefinition> hStrong;
    hStrong = hDef;
    if (!hStrong.m_pBinding || !hStrong.m_pBinding->m_pData) {
        char szName[260] = {};
        const char* pszName = (hDef.m_pBinding && hDef.m_pBinding->m_Name)
                                  ? hDef.m_pBinding->m_Name->m_ResourceNameSymbol.String()
                                  : "";
        _V_strncpy(szName, pszName, sizeof(szName));
        static int s_nWarnCount = 0;
        if (s_nWarnCount < 10) {
            ++s_nWarnCount;
            Warning("Attempting to create unknown particle system '%s'\n", szName);
        }
        hStrong = g_pParticleSystemMgr->FindParticleSystem("particles/error/error.vpcf", true);
    }
    return CreateInternal(CWeakHandle<InfoForResourceTypeIParticleSystemDefinition>(hStrong.m_pBinding),
                          eAttachType, bAutoDestroy, nAttachmentPoint, vOriginOffset, pOwnerOverride);
}
