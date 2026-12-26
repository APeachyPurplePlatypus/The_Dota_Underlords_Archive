#pragma once
// src: tier1/surfaceproperties_kv3.cpp (host.dll:0x29b7b0..0x29b95d, LoadModelSurfaceProperties, 429B, 3 chunks)
// Reconstructed Source 2 Tier1 header: model surface properties KV3 loader (reuses read-only tier1/kv3.h).

#include <stddef.h>
#include <stdint.h>

#include "kv3.h"

struct ModelSurfaceSourceEntry_t {
    uint8_t m_OpaquePrefix[0x14]; // RULE-EXCEPTION: filler-member, opaque surface entry header before m_nSurfaceIndex at +0x14
    int32_t m_nSurfaceIndex;      // +0x14
};
static_assert(offsetof(ModelSurfaceSourceEntry_t, m_nSurfaceIndex) == 0x14, "ModelSurfaceSourceEntry_t::m_nSurfaceIndex");

class IModelSurfacePropertiesSource {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual int GetCount() = 0;                                // +0x10 (slot 2)
    virtual ModelSurfaceSourceEntry_t* GetEntry(int nIdx) = 0; // +0x18 (slot 3)
};

class IModelSurfacePropertiesDest {
public:
    virtual void SetCount(int nCount) = 0;                         // +0x00 (slot 0)
    virtual void PrepareSurface(int nIdx, int nSurfaceIndex) = 0;  // +0x08 (slot 1)
    virtual void ApplySurfaceKV3(int nIdx, KeyValues3* pKV) = 0;   // +0x10 (slot 2)
};

void BuildModelSurfaceIndexMap(CUtlVectorFixedGrowableKV3<int, 256>* pOut, KeyValues3* pKV, IModelSurfacePropertiesSource* pSrc); // src: host.dll:0x29b5d0
bool LoadModelSurfaceProperties(IModelSurfacePropertiesDest* pDest, KeyValues3* pKV, IModelSurfacePropertiesSource* pSrc);        // src: host.dll:0x29b7b0 (429B, 3 chunks)
