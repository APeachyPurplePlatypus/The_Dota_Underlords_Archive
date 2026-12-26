// src: disasm server.dll:0x3ac580 / client.dll:0x261480 (276 B, 3 ch x2);
//      reads frozen source2/tier1/utlmemory.h read-only.
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/shared_engine_helpers_g13.h"

void PrecacheModelResource(const char* pszModelName, IModelResourcePrecacher* pPrecacher) { // src: server.dll:0x3ac580, client.dll:0x261480 (276 B, 3 ch)
    if (pPrecacher->IsSkippingPrecache()) {
        return;
    }
    char szPath[260];
    if (pszModelName && pszModelName[0] != '\0') {
        const char* pszExt = V_GetFileExtension(pszModelName);
        if (pszExt && V_stricmp_fast(pszExt, "mdl") == 0) {
            _V_strncpy(szPath, pszModelName, sizeof(szPath));
            _V_SetExtension(szPath, ".vmdl", sizeof(szPath));
        } else {
            _V_strncpy(szPath, pszModelName, sizeof(szPath));
            if (!pszExt) {
                _V_SetExtension(szPath, ".vmdl", sizeof(szPath));
            }
        }
        pPrecacher->PrecacheResource(szPath, (void*)&ModelResourcePrecacheCallback);
    } else {
        szPath[0] = '\0';
        if (LoggingSystem_IsChannelEnabled(LOG_ENGINE_HELPER, LS_MESSAGE)) {
            LoggingSystem_Log(LOG_ENGINE_HELPER, LS_MESSAGE, "Attempting to precache model, but model name is NULL or empty\n");
        }
    }
}
