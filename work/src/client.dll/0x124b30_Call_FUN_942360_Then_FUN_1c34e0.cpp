// src: FUN_124b30; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern char g_Global_ad225e0;
extern char g_Global_ad22758;
extern unsigned char g_Global_ecfb91;
extern void* FUN_1c34e0(void*, void*);
extern void FUN_942360(void*, void*, void*, int, unsigned char);
unsigned char Call_FUN_942360_Then_FUN_1c34e0(void* arg0, void* arg1) {
    FUN_942360(FUN_1c34e0(arg0, arg1), &g_Global_ad225e0, &g_Global_ad22758, 0, g_Global_ecfb91);
    return 1;
}
