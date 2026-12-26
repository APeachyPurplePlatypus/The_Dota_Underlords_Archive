// src: FUN_abb3a0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern char g_Global_a111c968;
extern void FUN_abaee0(void*, void*, void*, void*, void*);
void Call_FUN_abaee0(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_abaee0(&g_Global_a111c968, arg0, arg1, arg2, arg3);
    return;
}
