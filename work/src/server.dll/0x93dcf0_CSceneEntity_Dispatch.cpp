// src: RTTI (.?AVCSceneEntity@@ in server.dll);
//      reuses work/include/source2/server_entities.h read-only.
// Reconstructed Source 2 server CSceneEntity::SceneNotify (server.dll:0x93dcf0, 118 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_entities.h"

bool SceneHelper_IsValidName(const char* pszName); // src: server.dll:0xb05770
void SceneHelper_Dispatch(void* pArg3, void* pArg2, const char* pszName, bool bRestoring, bool bValid); // src: server.dll:0x3aeda0

// server.dll:0x93dcf0 (118 B)
void CSceneEntity_Dispatch(CSceneEntity* pSelf, void* pArg2, void* pArg3, const char* pszName) {
    bool bValid = false;
    if (SceneHelper_IsValidName(pszName)) {
        bValid = true;
    }
    SceneHelper_Dispatch(pArg3, pArg2, pszName, pSelf->m_bRestoring, bValid);
}
