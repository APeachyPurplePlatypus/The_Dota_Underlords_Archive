// src: FUN_84c210; RTTI CSource2Server vtable slot 31
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CSource2Server {
public:
    void* VFunc_31(void* arg1, void* arg2);
};

class CTargetObj1;
class CObjAt0;
class CTargetObj1 {
public:
    CObjAt0* unk_0;  // +0x0; name unknown
};
static_assert(offsetof(CTargetObj1, unk_0) == 0x0, "CTargetObj1::unk_0 offset");
static_assert(offsetof(CTargetObj1, unk_0) == 0x0, "CTargetObj1::unk_0 offset");
class CObjAt0 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void* VFunc_0();
};
extern void* g_Global_12a9778;
extern char g_Global_ac8cc32;
extern void* g_Global_12538a0;
extern int FUN_b27530(void*, void*, void*);
extern CTargetObj1* FUN_40a500(void*, int);
void* CSource2Server::VFunc_31(void* arg1, void* arg2) {
    if (g_Global_12a9778 == 0) {
        return &g_Global_ac8cc32;
    }
    int rv0 = FUN_b27530(g_Global_12538a0, arg1, arg2);
    CTargetObj1* rv1 = FUN_40a500(g_Global_12a9778, rv0);
    if (rv1 == 0) {
        return &g_Global_ac8cc32;
    }
    return rv1->unk_0->VFunc_0();
}
