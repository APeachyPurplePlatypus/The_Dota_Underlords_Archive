// src: engine/host/gamemodelinfo.cpp (`host.dll:0x1e5c50`, CGameModelInfoServer::GetModelRenderBounds, 157 B)
//      vtable CGameModelInfoServer host.dll:0x33d830 slot 15 (+0x78) and CGameModelInfoClient host.dll:0x33d730 slot 15
// Reconstructed Source 2 Translation Unit: host/gamemodelinfo_server_renderbounds.cpp
// Canonical recipe: area=engine (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include "source2/host_modelinfo.h"

static inline CModelRuntime* GetModelFromHandle(HModelStrongHandle hModel) { // src: guess - dereference strong model handle if refcount > 0
    if (hModel.m_pBinding && hModel.m_pBinding->m_nRefCount.load(std::memory_order_relaxed) > 0) {
        return hModel.m_pBinding->m_pModel;
    }
    return nullptr;
}

void CGameModelInfoServer::GetModelRenderBounds(HModelStrongHandle hModel, VectorModelInfo& mins, VectorModelInfo& maxs) { // src: host.dll:0x1e5c50 (157B)
    CModelRuntime* pModel = GetModelFromHandle(hModel);
    if (pModel) {
        pModel->GetRenderBounds(mins, maxs);
        if (mins == g_vec3ModelOrigin && maxs == g_vec3ModelOrigin) {
            pModel->GetBounds(mins, maxs);
        }
    } else {
        mins.Init();
        maxs.Init();
    }
}
