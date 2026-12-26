// src: engine/host/gamemodelinfo.cpp (`host.dll:0x1e5b40`, `0x1e5b80`, `0x1e5be0` — CGameModelInfoServer)
// Reconstructed Source 2 Translation Unit: host/gamemodelinfo_server.cpp
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, zero extra flags).

#include <xmmintrin.h>
#include "../../include/source2/host_modelinfo.h"

bool CGameModelInfoServer::IsModelLoaded(const char* pszName) { // src: host.dll:0x1e5b40 (60B)
    HModelStrongHandle hModel = FindOrLoadModel(pszName);
    if (hModel.m_pBinding && hModel.m_pBinding->m_nRefCount.load(std::memory_order_relaxed) > 0 && hModel.m_pBinding->m_pModel != nullptr) {
        return true;
    }
    return false;
}

bool CGameModelInfoServer::GetModelName(const HModelStrongHandle* pModel, char* pOutBuf, int nBufSize) { // src: host.dll:0x1e5b80 (80B)
    const ModelResourceBinding_t* pBinding = pModel->m_pBinding;
    const char* pszName;
    if (pBinding && pBinding->m_ppResourceName) {
        const char* pStr = *pBinding->m_ppResourceName;
        pszName = pStr ? pStr : "";
    } else {
        pszName = "";
    }
    _V_strncpy(pOutBuf, pszName, nBufSize);
    return pModel->m_pBinding != nullptr;
}

float CGameModelInfoServer::GetModelRadius(const HModelStrongHandle* pModel) { // src: host.dll:0x1e5be0 (109B)
    VectorModelInfo vMaxs, vMins;
    GetModelBounds(*pModel, vMins, vMaxs);
    float dx = vMaxs.x - vMins.x;
    float dy = vMaxs.y - vMins.y;
    float dz = vMaxs.z - vMins.z;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx + dz * dz))) * 0.5f;
}
