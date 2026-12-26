// src: FUN_01c3a0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

extern char g_Global_a114c990;
extern char g_Global_ad4aa70;
extern char g_Global_ad08200;
extern char g_Global_ac72030;
extern void FUN_bf9620(void*, void*, void*, long long);
extern void FUN_c2e670(void*);
void Call_FUN_bf9620_Then_FUN_c2e670() {
    FUN_bf9620(&g_Global_a114c990, &g_Global_ad4aa70, &g_Global_ad08200, 0x200000000);
    FUN_c2e670(&g_Global_ac72030);
}
