// src: FUN_b6e580; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern char g_Global_a1255058;
extern void FUN_b6e0c0(void*, void*, void*, void*, void*);
void Call_FUN_b6e0c0(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_b6e0c0(&g_Global_a1255058, arg0, arg1, arg2, arg3);
    return;
}
