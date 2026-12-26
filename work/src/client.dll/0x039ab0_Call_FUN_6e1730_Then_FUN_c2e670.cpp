// src: FUN_039ab0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

extern char g_Global_a10b2350;
extern char g_Global_ac78600;
extern void FUN_6e1730(void*, int, void*);
extern void FUN_c2e670(void*);
void Call_FUN_6e1730_Then_FUN_c2e670(void* arg0, void* arg1, void* arg2) {
    FUN_6e1730(&g_Global_a10b2350, 0, arg2);
    FUN_c2e670(&g_Global_ac78600);
}
