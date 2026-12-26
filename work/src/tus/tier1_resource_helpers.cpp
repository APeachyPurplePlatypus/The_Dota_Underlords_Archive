// src: public/modellib/model_types.h, modellib/model.cpp
//      host.dll:0x29b300 (165B x3 — CModel::GetModelBounds; PermModelInfo_t schema verified in meshsystem.dll)
// Reconstructed Source 2 Translation Unit: tier1/resource_helpers.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include <stddef.h>
#include <stdint.h>

struct VectorRes {
    float x, y, z;

    VectorRes& operator=(const VectorRes& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    bool operator==(const VectorRes& other) const; // src: host.dll:0x1e5a00
};
static_assert(sizeof(VectorRes) == 12, "VectorRes size");

extern VectorRes g_vec3ZeroBounds; // src: host.dll:0x3a8b20

// Source 2 CModel runtime header + embedded PermModelInfo_t bounds (schema: meshsystem.dll PermModelInfo_t)
struct CModel {
    const char* m_pszName;      // +0x00
    const void* m_pPermData;    // +0x08
    uint32_t m_nModelFlags;     // +0x10
    uint32_t m_nPermInfoFlags;  // +0x14 (PermModelInfo_t::m_nFlags)
    VectorRes m_vHullMin;       // +0x18 (PermModelInfo_t::m_vHullMin)
    VectorRes m_vHullMax;       // +0x24 (PermModelInfo_t::m_vHullMax)
    VectorRes m_vViewMin;       // +0x30 (PermModelInfo_t::m_vViewMin)
    VectorRes m_vViewMax;       // +0x3C (PermModelInfo_t::m_vViewMax)

    void GetBounds(VectorRes* pOutMin, VectorRes* pOutMax) const; // src: host.dll:0x29b300 (165B x3)
};
static_assert(offsetof(CModel, m_vHullMin) == 0x18, "CModel::m_vHullMin offset");
static_assert(offsetof(CModel, m_vViewMin) == 0x30, "CModel::m_vViewMin offset");

void CModel::GetBounds(VectorRes* pOutMin, VectorRes* pOutMax) const { // src: host.dll:0x29b300 (165B x3)
    if (g_vec3ZeroBounds == m_vViewMin && g_vec3ZeroBounds == m_vViewMax) {
        *pOutMin = m_vHullMin;
        *pOutMax = m_vHullMax;
    } else {
        *pOutMin = m_vViewMin;
        *pOutMax = m_vViewMax;
    }
}
