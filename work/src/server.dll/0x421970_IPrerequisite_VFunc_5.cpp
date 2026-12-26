// src: FUN_421970; RTTI IPrerequisite vtable slot 5
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class IPrerequisite;
class IPrerequisite {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual void VFunc_3();
    virtual void* VFunc_4();
    void VFunc_5(int arg1, void* arg2);
};
extern char g_unk_ae36548;
extern char g_unk_ae36558;
extern void FUN_422b80(void*, int, void*, void*, void*);
void IPrerequisite::VFunc_5(int arg1, void* arg2) {
    FUN_422b80(arg2, arg1, &g_unk_ae36548, &g_unk_ae36558, this->VFunc_4());
    return;
}
