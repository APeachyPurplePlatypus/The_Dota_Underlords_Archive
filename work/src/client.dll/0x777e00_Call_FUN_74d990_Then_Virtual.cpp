// src: FUN_777e00; owning class unknown (inventory tag ?$CRenderingPipelineFactory@VCRenderingPipelineDota@@)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner777e00;
class CTargetObj1;
class CUnkOwner777e00 {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    char m_sub_10;
    void Call_FUN_74d990_Then_Virtual(void* arg1, void* arg2, void* arg3);
};
class CTargetObj1 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual void VFunc_3();
    virtual void VFunc_4();
    virtual void VFunc_5();
    virtual void VFunc_6();
    virtual void VFunc_7();
    virtual void VFunc_8();
    virtual void VFunc_9();
    virtual void VFunc_10();
    virtual void VFunc_11();
    virtual void VFunc_12();
    virtual void VFunc_13();
    virtual void VFunc_14();
    virtual void VFunc_15();
    virtual void VFunc_16();
    virtual void VFunc_17();
    virtual void VFunc_18();
    virtual void VFunc_19();
    virtual void VFunc_20();
    virtual void VFunc_21();
    virtual void VFunc_22();
    virtual void VFunc_23();
    virtual void VFunc_24();
    virtual void VFunc_25(void*);
};
extern CTargetObj1* g_Global_111bd70;
extern void FUN_74d990(void*, void*, void*, void*);
void CUnkOwner777e00::Call_FUN_74d990_Then_Virtual(void* arg1, void* arg2, void* arg3) {
    FUN_74d990(&this->m_sub_10, arg1, arg2, arg3);
    g_Global_111bd70->VFunc_25(&this->m_sub_10);
}
