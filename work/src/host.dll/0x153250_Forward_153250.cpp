// src: FUN_153250; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern char g_Global_a32c380;
extern char g_Global_a32a810;
extern char g_Global_a153230;
extern void FUN_149b80(void*, void*, void*, void*);
extern void FUN_232920(void*, int);
extern float FUN_1f3470(void*, void*);
extern void FUN_251850(float);
void Forward_153250(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_149b80(arg0, arg1, arg2, arg3);
    FUN_232920(&g_Global_a32c380, 0x2fab);
    float rv2 = FUN_1f3470(&g_Global_a32a810, &g_Global_a153230);
    FUN_251850(rv2);
}
