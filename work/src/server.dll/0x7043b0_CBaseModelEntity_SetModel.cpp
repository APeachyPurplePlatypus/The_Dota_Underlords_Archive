// src: public Source SDK game/server/baseanimating.cpp / util.cpp UTIL_SetModel; the client form is client_entity_model.h SetEntityModel.
#define GAME_DLL
#include "source2/server_entity_component.h"
#include "source2/interfaces/igamemodelinfo.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
__declspec(dllimport) const char* V_GetFileExtension(const char* path);
__declspec(dllimport) void _V_SetExtension(char* path, const char* extension, int pathBufferSize);
}
extern int LOG_ENGINE_HELPER; // src: server.dll:0x127ebec

extern IGameModelInfo* g_pGameModelInfoServer; // src: server.dll:0x12b6388

// The file name of the model resource. guess: name; expanded in 0x7ff170 and 0x3ac580 too
inline void GetModelResourceName(const char* pszModelName, char* pszOut, int nOutSize) {
    if (pszModelName && pszModelName[0] != '\0') {
        const char* pszExt = V_GetFileExtension(pszModelName);
        if (pszExt && V_stricmp_fast(pszExt, "mdl") == 0) {
            _V_strncpy(pszOut, pszModelName, nOutSize);
            _V_SetExtension(pszOut, ".vmdl", nOutSize);
        } else {
            _V_strncpy(pszOut, pszModelName, nOutSize);
            if (!pszExt)
                _V_SetExtension(pszOut, ".vmdl", nOutSize);
        }
    } else {
        pszOut[0] = '\0';
        if (LoggingSystem_IsChannelEnabled(LOG_ENGINE_HELPER, LS_MESSAGE))
            LoggingSystem_Log(LOG_ENGINE_HELPER, LS_MESSAGE, "Attempting to precache model, but model name is NULL or empty\n");
    }
}

// The skeleton takes the handle after the node was found.
inline void SetSkeletonModel(CGameSceneNode* pSceneNode, HModel hModel) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pSceneNode->GetSkeletonForAnim());
    if (pSkeleton)
        pSkeleton->SetModel(hModel);
}

inline void SetEntityModel(CBaseModelEntity* pEntity, HModel hModel) {
    CGameSceneNode* pSceneNode = GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode;
    SetSkeletonModel(pSceneNode, hModel);
    pEntity->SetCollisionBoundsFromModel(hModel);
    pEntity->Unk_212();
}

// server.dll:0x7043b0 (373 B)
void CBaseModelEntity::SetModel(const char* pszModelName) {
    char szResourceName[260];
    GetModelResourceName(pszModelName, szResourceName, sizeof(szResourceName));
    HModel hModel = g_pGameModelInfoServer->FindOrLoadModel(szResourceName);
    SetEntityModel(this, hModel);
}
