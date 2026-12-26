// src: public Source SDK game/client/c_rope.cpp CRopeManager::RopeRenderData_t (m_aRenderCache). client.dll:0x812970 (253 B) is
//      called twice by ~CRopeManager (client.dll:0x7ff9b0) for the vector at +0x08; an element is a material handle, a count and
//      128 rope pointers (0x410 bytes).
#include "../../include/source2/resource_strong_handle.h"
#include "../../include/source2/tier1/utlvector.h"

class C_RopeKeyframe;

#define MAX_ROPE_RENDERCACHE 128

class CRopeManager {
public:
    struct RopeRenderData_t {
        CStrongHandle<InfoForResourceTypeIMaterial2> m_hMaterial; // +0x000
        int m_nCacheCount;                                        // +0x008
        C_RopeKeyframe* m_aCache[MAX_ROPE_RENDERCACHE];           // +0x010
    };
};
static_assert(sizeof(CRopeManager::RopeRenderData_t) == 0x410, "RopeRenderData_t size");

template void CUtlVector<CRopeManager::RopeRenderData_t>::Purge();
