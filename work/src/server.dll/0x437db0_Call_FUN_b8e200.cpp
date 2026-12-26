// src: FUN_437db0; owning class unknown (inventory tag CItemGeneric; stub shared by 6 vtables)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

extern float g_Global_ffb66d4;
extern float g_Global_ffb64e0;
extern void FUN_b8e200(void*, float, float, void*);
void* Call_FUN_b8e200(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_b8e200(arg1, g_Global_ffb66d4, g_Global_ffb64e0, arg3);
    return arg1;
}
