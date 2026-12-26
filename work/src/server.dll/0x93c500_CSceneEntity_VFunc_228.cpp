// src: FUN_93c500; RTTI CSceneEntity vtable slot 228
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.29.30037 /Ob3
#include <stddef.h>

class CSceneEntity {
public:
    int VFunc_228(void* arg1, void* arg2, void* arg3);
};

extern char g_unk_ae31408;
extern void* FUN_b04320(void*);
extern "C" __declspec(dllimport) int V_stricmp_fast(void*, void*);
extern int FUN_7e74d0(void*, void*, void*, int, void*);
int CSceneEntity::VFunc_228(void* arg1, void* arg2, void* arg3) {
    int rv1 = V_stricmp_fast(FUN_b04320(arg3), &g_unk_ae31408);
    if (rv1 == 0) {
        return rv1;
    }
    return FUN_7e74d0(arg2, arg1, arg3, 0, this);
}
