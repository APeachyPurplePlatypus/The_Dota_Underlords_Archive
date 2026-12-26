// src: FUN_705f00; RTTI CGameEntitySystem vtable slot 19
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CGameEntitySystem {
public:
    void VFunc_19(int arg1, void* arg2);
};

extern void FUN_2ab4f0(void*);
extern void FUN_a58590(void*, int, void*);
void CGameEntitySystem::VFunc_19(int arg1, void* arg2) {
    FUN_2ab4f0(this);
    FUN_a58590(this, arg1, arg2);
}
