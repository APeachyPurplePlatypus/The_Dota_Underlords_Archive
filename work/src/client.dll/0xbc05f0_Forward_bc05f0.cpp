// src: FUN_bc05f0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern char g_Global_acdd9a0;
extern char g_Global_acdd9d0;
extern "C" __declspec(dllimport) void Msg(void*, void*, void*, void*);
extern "C" __declspec(dllimport) void Msg(void*);
void Forward_bc05f0(void* arg0, void* arg1, void* arg2, void* arg3) {
    Msg(&g_Global_acdd9a0, arg1, arg2, arg3);
    Msg(&g_Global_acdd9d0);
}
