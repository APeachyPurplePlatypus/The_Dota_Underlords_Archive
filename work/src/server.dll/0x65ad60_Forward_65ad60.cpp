// src: FUN_65ad60; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern char g_Global_aec6320;
extern char g_Global_aecdb28;
extern char g_Global_a65ad40;
extern void FUN_6516a0(void*, void*, void*, void*);
extern void FUN_aa3890(void*, int);
extern float FUN_a76a60(void*, void*);
extern void FUN_adea30(float);
void Forward_65ad60(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_6516a0(arg0, arg1, arg2, arg3);
    FUN_aa3890(&g_Global_aec6320, 0x2fab);
    float rv2 = FUN_a76a60(&g_Global_aecdb28, &g_Global_a65ad40);
    FUN_adea30(rv2);
}
