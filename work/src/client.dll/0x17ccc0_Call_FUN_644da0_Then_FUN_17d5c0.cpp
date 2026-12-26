// src: FUN_17ccc0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

extern char g_Global_a11570b0;
extern void FUN_644da0(void*, int, void*, void*);
extern void FUN_17d5c0(void*);
unsigned char Call_FUN_644da0_Then_FUN_17d5c0(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_644da0(&g_Global_a11570b0, 0, arg2, arg3);
    FUN_17d5c0(arg0);
    return 1;
}
