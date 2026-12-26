// src: str "Attempting to precache model, but model name is NULL or empty"; the name part is the one of PrecacheModelResource
//      (client.dll:0x261480); callers pass a model name (public SDK CBaseModelEntity::SetModel)
#include "source2/client_entity_model.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
__declspec(dllimport) const char* V_GetFileExtension(const char* path);
__declspec(dllimport) void _V_SetExtension(char* path, const char* extension, int pathBufferSize);
}

extern int LOG_CLIENT; // src: client.dll:0x115ac8c

// guess: name. Makes the resource name of a model: "mdl" and missing extensions become ".vmdl".
static inline void GetModelResourceName(const char* pszModelName, char (&szPath)[260]) {
    if (pszModelName && pszModelName[0] != '\0') {
        const char* pszExt = V_GetFileExtension(pszModelName);
        if (pszExt && V_stricmp_fast(pszExt, "mdl") == 0) {
            _V_strncpy(szPath, pszModelName, sizeof(szPath));
            _V_SetExtension(szPath, ".vmdl", sizeof(szPath));
        } else {
            _V_strncpy(szPath, pszModelName, sizeof(szPath));
            if (!pszExt)
                _V_SetExtension(szPath, ".vmdl", sizeof(szPath));
        }
    } else {
        szPath[0] = '\0';
        if (LoggingSystem_IsChannelEnabled(LOG_CLIENT, LS_MESSAGE))
            LoggingSystem_Log(LOG_CLIENT, LS_MESSAGE, "Attempting to precache model, but model name is NULL or empty\n");
    }
}

// client.dll:0x6000c0 (374 B)
void C_BaseModelEntity::SetModel(const char* pszModelName) {
    char szPath[260];
    GetModelResourceName(pszModelName, szPath);
    HModel hModel = g_pModelInfo->FindOrLoadModel(szPath);
    SetEntityModel(this, hModel);
}
