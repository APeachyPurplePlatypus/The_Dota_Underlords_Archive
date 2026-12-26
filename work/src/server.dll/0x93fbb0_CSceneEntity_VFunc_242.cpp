// src: FUN_93fbb0; RTTI CSceneEntity vtable slot 242
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CSceneEntity {
public:
    void VFunc_242(void* arg1, void* arg2, void* arg3);
};

extern unsigned char FUN_b06d60(void*, void*, void*, void*);
extern void* FUN_b04a60(void*);
extern void FUN_b07780(void*, unsigned char, float, float);
void CSceneEntity::VFunc_242(void* arg1, void* arg2, void* arg3) {
    unsigned char rv0 = FUN_b06d60(arg1, arg1, arg2, arg3);
    if (rv0 != 0) {
        return;
    }
    void* rv1 = FUN_b04a60(arg3);
    if (rv1 == 0) {
        return;
    }
    FUN_b07780(rv1, 1, 0.0f, 0.0f);
}
