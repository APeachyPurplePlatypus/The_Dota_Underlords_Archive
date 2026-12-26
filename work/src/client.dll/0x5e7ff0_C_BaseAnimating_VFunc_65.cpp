// src: FUN_5e7ff0; RTTI C_BaseAnimating vtable slot 65
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class C_BaseAnimating;
class CObjAt288;
class C_BaseAnimating {
public:
    const void* vfptr;  // vtable pointer (class has an RTTI vtable)
    long long m_iszPrivateVScripts;  // src: schema CEntityInstance.m_iszPrivateVScripts +0x8
    unsigned char m_pEntity[16];  // src: schema CEntityInstance.m_pEntity +0x10
    unsigned char m_worldGroupId[16];  // src: schema CEntityInstance.m_worldGroupId +0x20
    unsigned long long m_CScriptComponent;  // src: schema CEntityInstance.m_CScriptComponent +0x30
    unsigned char unk38[16];  // not in schema
    unsigned long long m_CBodyComponent;  // src: schema C_BaseEntity.m_CBodyComponent +0x48
    unsigned char m_NetworkTransmitComponent[536];  // src: schema C_BaseEntity.m_NetworkTransmitComponent +0x50
    unsigned char m_sPredictionCopyComment[24];  // src: schema C_BaseEntity.m_sPredictionCopyComment +0x268
    long long m_nLastThinkTick;  // src: schema C_BaseEntity.m_nLastThinkTick +0x280
    CObjAt288* m_pGameSceneNode;  // src: schema C_BaseEntity.m_pGameSceneNode +0x288
    void VFunc_65(void* arg1, void* arg2, void* arg3);
};
static_assert(__builtin_offsetof(C_BaseAnimating, m_CBodyComponent) == 0x48, "layout");
static_assert(__builtin_offsetof(C_BaseAnimating, m_NetworkTransmitComponent) == 0x50, "layout");
static_assert(__builtin_offsetof(C_BaseAnimating, m_sPredictionCopyComment) == 0x268, "layout");
static_assert(__builtin_offsetof(C_BaseAnimating, m_nLastThinkTick) == 0x280, "layout");
static_assert(__builtin_offsetof(C_BaseAnimating, m_pGameSceneNode) == 0x288, "layout");
class CObjAt288 {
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
    virtual void* VFunc_8(void*, void*, void*);
};
extern void FUN_770a90(void*, void*);
void C_BaseAnimating::VFunc_65(void* arg1, void* arg2, void* arg3) {
    void* rv0 = this->m_pGameSceneNode->VFunc_8(arg1, arg2, arg3);
    FUN_770a90(rv0, arg1);
}
