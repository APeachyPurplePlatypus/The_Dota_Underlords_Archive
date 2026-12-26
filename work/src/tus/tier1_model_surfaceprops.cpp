// src: tier1/surfaceproperties_kv3.cpp (host.dll:0x29b7b0..0x29b95d, LoadModelSurfaceProperties, 429B, 3 chunks)
// Reconstructed Source 2 Translation Unit: LoadModelSurfaceProperties.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/tier1/tier1_model_surfaceprops.h"

bool LoadModelSurfaceProperties(IModelSurfacePropertiesDest* pDest, KeyValues3* pKV, IModelSurfacePropertiesSource* pSrc) { // src: host.dll:0x29b7b0 (429B, 3 chunks)
    if (pSrc) {
        int nCount = pSrc->GetCount();
        pDest->SetCount(nCount);
        CUtlVectorFixedGrowableKV3<int, 256> vecSurfaceMap;
        BuildModelSurfaceIndexMap(&vecSurfaceMap, pKV, pSrc);
        for (int i = 0; i < nCount; ++i) {
            int nSurfaceIndex = pSrc->GetEntry(i)->m_nSurfaceIndex;
            if (nSurfaceIndex >= 0) {
                pDest->PrepareSurface(i, nSurfaceIndex);
            }
            int nMapIdx = vecSurfaceMap[i];
            if (nMapIdx >= 0) {
                KeyValues3* pElem = pKV->GetArrayElementChecked(nMapIdx);
                pDest->ApplySurfaceKV3(i, pElem);
            }
        }
        return true;
    }
    return false;
}
