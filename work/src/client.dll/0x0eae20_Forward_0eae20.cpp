// src: FUN_0eae20; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

extern void* FUN_ec440(void*, void*, void*, void*);
extern void* FUN_c5400(void*);
extern void FUN_93d8c0(void*, void*, void*, int);
unsigned char Forward_0eae20(void* arg0, void* arg1, void* arg2, void* arg3) {
    void* rv0 = FUN_ec440(arg0, arg1, arg2, arg3);
    void* rv1 = FUN_c5400(arg0);
    FUN_93d8c0(arg0, rv0, rv1, 2);
    return 1;
}
