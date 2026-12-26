// src: FUN_1825c0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

extern char g_Global_ad147c0;
extern "C" __declspec(dllimport) void ThreadShellExecuteEx(void*, void*, int, int);
unsigned char Forward_1825c0(void* arg0, void* arg1, void* arg2) {
    ThreadShellExecuteEx(&g_Global_ad147c0, arg2, 0, 0);
    return 1;
}
