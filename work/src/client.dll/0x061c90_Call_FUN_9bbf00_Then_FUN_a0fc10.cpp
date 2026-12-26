// src: FUN_061c90; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern char g_Global_a979650;
extern void* FUN_a0fc10(void*, void*);
extern void FUN_9bbf00(void*, int, unsigned char, int, unsigned char, void*);
void Call_FUN_9bbf00_Then_FUN_a0fc10(void* arg0, void* arg1) {
    FUN_9bbf00(FUN_a0fc10(arg0, arg1), 0xc358, 0xe, 0, 0, &g_Global_a979650);
    return;
}
