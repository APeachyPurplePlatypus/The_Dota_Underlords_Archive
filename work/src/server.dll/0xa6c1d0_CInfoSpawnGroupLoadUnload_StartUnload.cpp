// src: RTTI (`??_7CInfoSpawnGroupLoadUnload@@6B@`); schema (`work/schemas/server.dll.json`:
//      `CInfoSpawnGroupLoadUnload::m_iszSpawnGroupName` @ +0x4e0);
//      str (`"SV:  InputStartSpawnGroupUnload(%s)\n"` @ server.dll:0xfb0080);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log.
// Reconstructed CInfoSpawnGroupLoadUnload input handler (chained, 3 chunks / 218 B): when the named spawn group
// exists, log the request and start the unload think.
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /d2OptimizeMagicStatics-`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_entities.h"

extern int LOG_SPAWNGROUP; // server.dll:0x127ebec

class ISpawnGroupManager {
public:
    uint32_t FindSpawnGroupByName(const char* pszName); // server.dll:0x40a760
};
extern ISpawnGroupManager* g_pSpawnGroupMgr; // server.dll:0x12a9778

void FUN_00a6c2b0(); // src: server.dll:0xa6c2b0 (unload think)

// server.dll:0xa6c1d0 (68 B head + 139 B + 11 B); method on CInfoSpawnGroupLoadUnload, name unknown.
void FUN_00a6c1d0(CInfoSpawnGroupLoadUnload* pSpawnGroup) {
    const char* pszName = pSpawnGroup->m_iszSpawnGroupName.m_pString ? pSpawnGroup->m_iszSpawnGroupName.m_pString : "";
    if (g_pSpawnGroupMgr->FindSpawnGroupByName(pszName)) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP, LS_WARNING)) {
            LoggingSystem_Log(LOG_SPAWNGROUP, LS_WARNING, "SV:  InputStartSpawnGroupUnload(%s)\n", pszName);
        }
        pSpawnGroup->SetThink(&FUN_00a6c2b0, 0.0f, nullptr, nullptr);
        pSpawnGroup->SetNextThink(!gpGlobals ? 0.0f : gpGlobals->GetCurTime(), nullptr);
    }
}
