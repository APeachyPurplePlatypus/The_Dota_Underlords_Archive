// src: FUN_1c2050; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

extern void FUN_1c18c0(void*, void*, void*, void*);
extern void FUN_2a8218(void*, int);
void* Call_FUN_1c18c0_Then_FUN_2a8218(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_1c18c0(arg0, arg1, arg2, arg3);
    FUN_2a8218(arg0, 0x688);
    return arg0;
}
