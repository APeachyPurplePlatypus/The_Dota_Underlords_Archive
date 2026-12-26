// src: FUN_640a10; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern char g_Global_aebf900;
extern char g_Global_aebf8d8;
extern char g_Global_a6409c0;
extern void FUN_aa3890(void*, int, void*, void*);
extern float FUN_a76a60(void*, void*);
extern void FUN_adea30(float);
void Forward_640a10(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_aa3890(&g_Global_aebf900, 0x2227, arg2, arg3);
    float rv1 = FUN_a76a60(&g_Global_aebf8d8, &g_Global_a6409c0);
    FUN_adea30(rv1);
}
