// src: FUN_93b6f0; RTTI CSceneEntity vtable slot 10
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CSceneEntity {
public:
    void VFunc_10(void* arg1, void* arg2, void* arg3);
};

extern void* g_Global_12bb080;
extern void FUN_940fd0(void*, void*, void*, void*);
extern void FUN_7d5ab0(void*);
extern void FUN_946180(void*, void*);
void CSceneEntity::VFunc_10(void* arg1, void* arg2, void* arg3) {
    FUN_940fd0(this, arg1, arg2, arg3);
    FUN_7d5ab0(this);
    if (g_Global_12bb080 == 0) {
        return;
    }
    FUN_946180(g_Global_12bb080, this);
}
