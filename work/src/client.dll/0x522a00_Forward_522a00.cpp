// src: FUN_522a00; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern char g_Global_adfd010;
extern char g_Global_adfcff0;
extern char g_Global_a5229b0;
extern void FUN_9e5c50(void*, int, void*, void*);
extern float FUN_99c5a0(void*, void*);
extern void FUN_9fc750(float);
void Forward_522a00(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_9e5c50(&g_Global_adfd010, 0x2227, arg2, arg3);
    float rv1 = FUN_99c5a0(&g_Global_adfcff0, &g_Global_a5229b0);
    FUN_9fc750(rv1);
}
