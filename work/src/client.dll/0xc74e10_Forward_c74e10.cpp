// src: FUN_c74e10; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

extern char g_Global_a1151860;
extern char g_Global_a1151828;
extern char g_Global_a324350;
extern void FUN_2d3860(void*, void*, void*, void*);
extern void FUN_c07410(void*, void*);
extern void FUN_c068d0(void*);
void Forward_c74e10(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_2d3860(&g_Global_a1151860, arg1, arg2, arg3);
    FUN_c07410(&g_Global_a1151828, &g_Global_a324350);
    FUN_c068d0(&g_Global_a1151828);
}
