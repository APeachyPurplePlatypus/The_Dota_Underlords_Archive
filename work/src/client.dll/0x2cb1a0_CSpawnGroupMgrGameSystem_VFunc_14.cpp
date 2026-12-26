// src: FUN_2cb1a0; RTTI CSpawnGroupMgrGameSystem vtable slot 14
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>
#include "../../include/source2/spawngroup_mgr.h"

extern int g_Global_115ac8c;
extern char g_Global_ad08df0;
extern char g_Global_ad7e328;
extern "C" __declspec(dllimport) unsigned char LoggingSystem_IsChannelEnabled(int, int, void*, void*);
extern "C" __declspec(dllimport) void LoggingSystem_Log(int, int, void*);
void* CSpawnGroupMgrGameSystem::VFunc_14(void* arg1, void* arg2, void* arg3) {
    (void)arg1;
    unsigned char rv0 = LoggingSystem_IsChannelEnabled(g_Global_115ac8c, 2, arg2, arg3);
    if (rv0 == 0) {
        return &g_Global_ad08df0;
    }
    LoggingSystem_Log(g_Global_115ac8c, 2, &g_Global_ad7e328);
    return &g_Global_ad08df0;
}
