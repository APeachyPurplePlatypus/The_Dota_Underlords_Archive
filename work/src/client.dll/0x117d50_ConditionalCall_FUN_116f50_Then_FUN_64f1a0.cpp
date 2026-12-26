// src: FUN_117d50; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern void* g_Global_1131b00;
extern char g_Global_a1158aa0;
extern void FUN_116f50(void*, void*, void*, void*);
extern void FUN_64f1a0(void*, int, unsigned char);
void ConditionalCall_FUN_116f50_Then_FUN_64f1a0(void* arg0, void* arg1, void* arg2, void* arg3) {
    if (g_Global_1131b00 != 0) {
        FUN_116f50(g_Global_1131b00, arg1, arg2, arg3);
        FUN_64f1a0(&g_Global_a1158aa0, 7, 1);
        return;
    }
}
