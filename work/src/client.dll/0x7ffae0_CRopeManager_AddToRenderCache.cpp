// src: RTTI (.?AVCRopeManager@@ in client.dll:0x7ffae0);
//      str "CRopeManager::AddToRenderCache count to large for cache!\n" @ client.dll:0xe74a48;
//      public SDK game/client/c_rope.cpp (CRopeManager::AddToRenderCache).
// Recipe: game area, 14.29.30148 valve /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
// Note: /GL LTCG is required so whole-program alias analysis proves g_pResourceHandleUtils does not
// alias RopeRenderData_t::m_hSolidMaterial, allowing PRE to hoist g_pResourceHandleUtils across the
// handle assignment in CStrongHandle::operator=.

#include "source2/client_rope_keyframe.h"
#include "source2/client_rope_manager.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

// client.dll:0x7ffae0 (546 B)
void CRopeManager::AddToRenderCache(C_RopeKeyframe* pRope) {
    if (!pRope->m_hMaterial.m_pBinding)
        return;

    int iRenderCache = 0;
    int nRenderCacheCount = m_aRenderCache.Count();
    for (; iRenderCache < nRenderCacheCount; ++iRenderCache) {
        if (reinterpret_cast<ResourceHandle_t>(pRope->m_hMaterial.m_pBinding) ==
            m_aRenderCache[iRenderCache].m_hSolidMaterial.m_pBinding)
            break;
    }

    if (iRenderCache == nRenderCacheCount) {
        iRenderCache = m_aRenderCache.AddToTail();
        m_aRenderCache[iRenderCache].m_hSolidMaterial =
            CWeakHandle<InfoForResourceTypeIMaterial2>(
                reinterpret_cast<ResourceHandle_t>(pRope->m_hMaterial.m_pBinding));
        m_aRenderCache[iRenderCache].m_nCacheCount = 0;
    }

    if (m_aRenderCache[iRenderCache].m_nCacheCount >= MAX_ROPE_RENDERCACHE) {
        Warning("CRopeManager::AddToRenderCache count to large for cache!\n");
        return;
    }

    m_aRenderCache[iRenderCache].m_aCache[m_aRenderCache[iRenderCache].m_nCacheCount] = pRope;
    ++m_aRenderCache[iRenderCache].m_nCacheCount;
}
