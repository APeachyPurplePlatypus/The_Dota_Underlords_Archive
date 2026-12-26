// src: FUN_73ea80; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

extern unsigned char FUN_a68690(void*, void*, void*, void*);
extern void FUN_73eab0(void*);
void ConditionalCall_FUN_a68690_Then_FUN_73eab0(void* arg0, void* arg1, void* arg2, void* arg3) {
    unsigned char rv0 = FUN_a68690(arg0, arg1, arg2, arg3);
    if (rv0 == 0) {
        return;
    }
    FUN_73eab0(arg0);
}
