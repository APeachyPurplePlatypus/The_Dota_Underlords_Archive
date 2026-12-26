// src: FUN_04a3a0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern char g_Global_a116deb0;
extern char g_Global_ae800a0;
extern char g_Global_a82ab70;
extern char g_Global_ae800f8;
extern char g_Global_ac7ef10;
extern void FUN_bf9050(void*, void*, void*, void*, long long, long long);
extern void FUN_c2e670(void*);
void Call_FUN_bf9050_Then_FUN_c2e670() {
    FUN_bf9050(&g_Global_a116deb0, &g_Global_ae800a0, &g_Global_a82ab70, &g_Global_ae800f8, 0x100000000, 0);
    FUN_c2e670(&g_Global_ac7ef10);
}
