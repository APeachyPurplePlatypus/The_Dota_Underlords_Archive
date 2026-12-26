// src: FUN_2cb120; RTTI CSpawnGroupMgrGameSystem vtable slot 11
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>
#include "../../include/source2/spawngroup_mgr.h"

extern int g_Global_115ac8c;
extern char g_Global_ad7e0b8;
extern "C" __declspec(dllimport) unsigned char LoggingSystem_IsChannelEnabled(int, int, void*, void*);
extern "C" __declspec(dllimport) void LoggingSystem_Log(int, int, void*);
int CSpawnGroupMgrGameSystem::VFunc_11(void* arg1, void* arg2, void* arg3) {
    (void)arg1;
    unsigned char rv0 = LoggingSystem_IsChannelEnabled(g_Global_115ac8c, 2, arg2, arg3);
    if (rv0 == 0) {
        return 0;
    }
    LoggingSystem_Log(g_Global_115ac8c, 2, &g_Global_ad7e0b8);
    return 0;
}
