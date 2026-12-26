// src: FUN_137b00; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern char g_Global_a3258f0;
extern char g_Global_a3258c8;
extern char g_Global_a137ab0;
extern void FUN_232920(void*, int, void*, void*);
extern float FUN_1f3470(void*, void*);
extern void FUN_251850(float);
void Forward_137b00(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_232920(&g_Global_a3258f0, 0x2227, arg2, arg3);
    float rv1 = FUN_1f3470(&g_Global_a3258c8, &g_Global_a137ab0);
    FUN_251850(rv1);
}
