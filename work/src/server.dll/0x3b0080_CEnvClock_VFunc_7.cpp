// src: FUN_3b0080; RTTI CEnvClock vtable slot 7
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CEnvClock {
public:
    void VFunc_7(void* arg1, void* arg2, void* arg3);
};

extern char g_unk_a3b0530;
extern void FUN_7d94a0(void*, void*, void*, void*);
extern void FUN_3a5850(void*, void*, float, int, long long);
void CEnvClock::VFunc_7(void* arg1, void* arg2, void* arg3) {
    FUN_7d94a0(this, arg1, arg2, arg3);
    FUN_3a5850(this, &g_unk_a3b0530, 0.0f, 0, 0);
    return;
}
