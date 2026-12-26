// src: FUN_53ce90; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern char g_Global_ae03ab0;
extern char g_Global_ae01ed8;
extern char g_Global_a53ce70;
extern void FUN_5337c0(void*, void*, void*, void*);
extern void FUN_9e5c50(void*, int);
extern float FUN_99c5a0(void*, void*);
extern void FUN_9fc750(float);
void Forward_53ce90(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_5337c0(arg0, arg1, arg2, arg3);
    FUN_9e5c50(&g_Global_ae03ab0, 0x2fab);
    float rv2 = FUN_99c5a0(&g_Global_ae01ed8, &g_Global_a53ce70);
    FUN_9fc750(rv2);
}
