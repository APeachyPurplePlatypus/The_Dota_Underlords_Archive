// src: FUN_bfb850; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

extern void* FUN_c0cbb0(void*);
extern void FUN_c0c3c0(void*, void*, int);
void Call_FUN_c0cbb0_Then_FUN_c0c3c0(void* arg0, int arg1) {
    void* rv0 = FUN_c0cbb0(arg0);
    FUN_c0c3c0(rv0, arg0, arg1);
}
