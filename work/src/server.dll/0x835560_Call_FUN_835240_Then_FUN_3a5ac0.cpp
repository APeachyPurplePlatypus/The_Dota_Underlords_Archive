// src: FUN_835560; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

extern float g_Global_ffb65f4;
extern void FUN_835240(void*, void*, void*, void*);
extern void FUN_3a5ac0(void*, float, int);
void Call_FUN_835240_Then_FUN_3a5ac0(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_835240(arg0, arg1, arg2, arg3);
    FUN_3a5ac0(arg0, g_Global_ffb65f4, 0);
}
