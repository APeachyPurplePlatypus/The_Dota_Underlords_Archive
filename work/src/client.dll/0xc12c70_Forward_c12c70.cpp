// src: FUN_c12c70; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

extern "C" __declspec(dllimport) int CloseHandle(void*, void*, void*);
extern "C" __declspec(dllimport) int GetLastError();
int Forward_c12c70(void* arg0, void* arg1, void* arg2) {
    int rv0 = CloseHandle(arg0, arg1, arg2);
    if (rv0 == 0) {
        return GetLastError();
    }
    return 0;
}
