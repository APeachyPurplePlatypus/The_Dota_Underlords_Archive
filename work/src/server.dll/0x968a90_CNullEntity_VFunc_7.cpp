// src: FUN_968a90; RTTI CNullEntity vtable slot 7
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CNullEntity {
public:
    void VFunc_7(void* arg1, void* arg2, void* arg3);
};

extern void* g_Global_12538a0;
extern void FUN_7d94a0(void*, void*, void*, void*);
extern void FUN_b2b7e0(void*, void*);
void CNullEntity::VFunc_7(void* arg1, void* arg2, void* arg3) {
    FUN_7d94a0(this, arg1, arg2, arg3);
    if (this == 0) {
        return;
    }
    FUN_b2b7e0(g_Global_12538a0, this);
}
