// src: RTTI (.?AVCInfoWorldLayer@@); schema (server.dll.json CInfoWorldLayer sizeof 0x480); str "defaultSession";
//      disasm server.dll:0x3cdad0 (160 B, 38 insns).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/info_world_layer.h"

void CInfoWorldLayer::Precache(CWorldLayerPrecacheCtx* pCtx) {
    PrecacheBase(pCtx);
    const char* pszWorld = m_worldName ? m_worldName : "";
    const char* pszLayer = m_layerName ? m_layerName : "";
    if (pszWorld && pszWorld[0] && pszLayer && pszLayer[0]) {
        char szPath[512];
        pCtx->m_pRes->BuildPath("defaultSession", pszWorld, pszLayer, nullptr, szPath, sizeof(szPath));
        pCtx->m_pRes->PrecacheResource(szPath);
    }
}
