// src: FUN_211e80; owning class unknown (inventory tag CDAC_GM_Puzzle; stub shared by 8 vtables)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

extern void* g_Global_12b5fc0;
extern unsigned char FUN_32d960(void*, void*, void*);
extern void FUN_1c7630(void*, void*);
void ConditionalCall_FUN_32d960_Then_FUN_1c7630(void* arg0, void* arg1, void* arg2, void* arg3) {
    unsigned char rv0 = FUN_32d960(arg1, arg2, arg3);
    if (rv0 == 0) {
        return;
    }
    FUN_1c7630(g_Global_12b5fc0, arg1);
}
