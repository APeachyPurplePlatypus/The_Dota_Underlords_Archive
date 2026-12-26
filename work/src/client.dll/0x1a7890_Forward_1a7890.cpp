// src: FUN_1a7890; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern void* FUN_f8230(void*, void*);
extern void FUN_ff640(void*, void*);
extern void FUN_1a6c30(void*);
unsigned char Forward_1a7890(void* arg0, void* arg1) {
    FUN_ff640(FUN_f8230(arg0, arg1), arg1);
    FUN_1a6c30(arg0);
    return 1;
}
