// src: FUN_bd4980; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

extern void* g_Global_125a5a8;
extern void FUN_be8ef0(void*, void*, void*, void*);
void* Call_FUN_be8ef0(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_be8ef0(g_Global_125a5a8, arg0, arg1, arg3);
    return arg0;
}
