// src: FUN_743400; RTTI C_PathParticleRope vtable slot 8
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class C_PathParticleRope {
public:
    void VFunc_8(int arg1);
};

extern void FUN_7c6d60(void*);
extern void FUN_742920(void*);
void C_PathParticleRope::VFunc_8(int arg1) {
    FUN_7c6d60(this);
    if (arg1 != 0) {
        return;
    }
    FUN_742920(this);
    return;
}
