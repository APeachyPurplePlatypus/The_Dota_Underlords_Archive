// src: FUN_2cb160; RTTI CSpawnGroupMgrGameSystem vtable slot 12
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>
#include "../../include/source2/spawngroup_mgr.h"

extern int g_Global_115ac8c;
extern char g_Global_ad7e2f8;
extern "C" __declspec(dllimport) unsigned char LoggingSystem_IsChannelEnabled(int, int, void*);
extern "C" __declspec(dllimport) void LoggingSystem_Log(int, int, void*);
unsigned char CSpawnGroupMgrGameSystem::VFunc_12(void* arg1, void* arg2) {
    (void)arg1;
    unsigned char rv0 = LoggingSystem_IsChannelEnabled(g_Global_115ac8c, 2, arg2);
    if (rv0 == 0) {
        return 0;
    }
    LoggingSystem_Log(g_Global_115ac8c, 2, &g_Global_ad7e2f8);
    return 0;
}
