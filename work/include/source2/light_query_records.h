#pragma once
// The list of lights that light queries read, with one record and one changed bit for each light.
// src: server.dll:0x3cebc0 / client.dll:0x28de50 (removal), server.dll:0x3f26d0 / client.dll:0x2b3420 (registration)
#include "tier1/utlvector.h"
#include "tier1/utlhashmaplarge.h"

class CLightComponent;
class CBaseLightProbeVolume;

// guess: name; one 260 byte record for each light, built by server.dll:0xb4340. Only its size is used here.
struct LightQueryRecord_t {
    uint32_t m_nUnreferenced[65];
};
static_assert(sizeof(LightQueryRecord_t) == 0x104, "LightQueryRecord_t size");

// The count type is unsigned here: FreeInts tests `m_numInts > 1` with jbe (server.dll:0x410a7b), CLargeVarBitVec with jle.
typedef CBitVecT<CVarBitVecBase<unsigned int> > CLightDirtyBits;

// The lights and light probe volumes that light queries read (extern name as in 0x3b2510_CEnvCombinedLightProbeVolume_UpdateOnRemove.cpp).
class CLightProbeManager { // guess: name
public:
    void RemoveVolume(CBaseLightProbeVolume* pVolume) {
        m_Volumes.FindAndFastRemove(pVolume);
    }

    // guess: name. The record of the last light moves into the gap and is marked as changed.
    void RemoveLight(CLightComponent* pLight) {
        int nIndex = m_Lights.Find(pLight);
        if (nIndex == -1)
            return;
        m_Lights.FastRemove(nIndex);
        m_Records.FastRemove(nIndex);
        m_DirtyRecords.Resize(m_DirtyRecords.GetNumBits() - 1);
        if (nIndex < m_Lights.Count())
            m_DirtyRecords.Set(nIndex);
    }

private:
    uint64_t m_nUnreferenced00[3];              // no use known
    CUtlVector<CLightComponent*> m_Lights;      // +0x18
    CUtlVector<LightQueryRecord_t> m_Records;   // +0x30
    CLightDirtyBits m_DirtyRecords;             // +0x48
    CUtlVector<CBaseLightProbeVolume*> m_Volumes; // +0x60, client.dll:0x276260
};

extern CLightProbeManager* g_pLightProbeManager; // src: server.dll:0x12a9768, client.dll:0x1184008
