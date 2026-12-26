// src: RTTI C_EnvVolumetricFogController; client.dll:0x288c10 snapshots scattering/anisotropy/draw-distance
//      into the start and default fields when the flag is 0, then registers this controller as the active
//      one on the volumetric fog manager (master controllers take priority over a non-null active).
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/client_env_volumetric_fog.h"

extern void FUN_7c6d60(C_BaseEntity* pEnt); // src: client.dll:0x7c6d60 (base entity helper)

// client.dll:0x288c10
void FUN_288c10(C_EnvVolumetricFogController* pThis, int nFlag) {
    FUN_7c6d60(pThis);
    if (nFlag == 0) {
        if (pThis->m_flStartScattering != pThis->m_flScattering)
            pThis->m_flStartScattering = pThis->m_flScattering;
        if (pThis->m_flStartAnisotropy != pThis->m_flAnisotropy)
            pThis->m_flStartAnisotropy = pThis->m_flAnisotropy;
        if (pThis->m_flStartDrawDistance != pThis->m_flDrawDistance)
            pThis->m_flStartDrawDistance = pThis->m_flDrawDistance;
        if (pThis->m_flDefaultScattering != pThis->m_flScattering)
            pThis->m_flDefaultScattering = pThis->m_flScattering;
        if (pThis->m_flDefaultAnisotropy != pThis->m_flAnisotropy)
            pThis->m_flDefaultAnisotropy = pThis->m_flAnisotropy;
        if (pThis->m_flDefaultDrawDistance != pThis->m_flDrawDistance)
            pThis->m_flDefaultDrawDistance = pThis->m_flDrawDistance;
    }
    CVolumetricFogManager* pMgr = g_pVolumetricFogManager;
    if (pMgr) {
        if (!pThis) {
            pMgr->m_pActive = pThis;
        } else if (pThis != pMgr->m_pActive) {
            if (pThis->m_bIsMaster || !pMgr->m_pActive) {
                pMgr->m_pActive = pThis;
            }
        }
    }
}
