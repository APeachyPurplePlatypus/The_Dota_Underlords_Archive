// src: FUN_061d60; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern void* FUN_a0f910(void*, void*);
extern void FUN_9bc020(void*, int, unsigned char, int, unsigned char);
void Call_FUN_9bc020_Then_FUN_a0f910(void* arg0, void* arg1) {
    FUN_9bc020(FUN_a0f910(arg0, arg1), 0xc350, 9, 0, 0);
    return;
}
