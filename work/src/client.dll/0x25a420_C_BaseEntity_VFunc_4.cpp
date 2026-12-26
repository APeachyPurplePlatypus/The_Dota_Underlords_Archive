// src: FUN_25a420; RTTI C_BaseEntity vtable slot 4
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CObjAt48;
class C_BaseEntity;
class CObjAt8;
class CObjAt48 {
public:
    unsigned char unk0[8];  // layout unknown
    CObjAt8* unk_8;  // +0x8; name unknown
};
static_assert(__builtin_offsetof(CObjAt48, unk_8) == 0x8, "layout");
class C_BaseEntity {
public:
    const void* vfptr;  // vtable pointer (class has an RTTI vtable)
    long long m_iszPrivateVScripts;  // src: schema CEntityInstance.m_iszPrivateVScripts +0x8
    unsigned char m_pEntity[16];  // src: schema CEntityInstance.m_pEntity +0x10
    unsigned char m_worldGroupId[16];  // src: schema CEntityInstance.m_worldGroupId +0x20
    unsigned long long m_CScriptComponent;  // src: schema CEntityInstance.m_CScriptComponent +0x30
    unsigned char unk38[16];  // not in schema
    CObjAt48* m_CBodyComponent;  // src: schema C_BaseEntity.m_CBodyComponent +0x48
    void VFunc_4(void* arg1);
};
static_assert(__builtin_offsetof(C_BaseEntity, m_CBodyComponent) == 0x48, "layout");
class CObjAt8 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual void VFunc_3(int, C_BaseEntity*);
};
extern void FUN_a673e0(void*, void*);
void C_BaseEntity::VFunc_4(void* arg1) {
    FUN_a673e0(this, arg1);
    this->m_CBodyComponent->unk_8->VFunc_3(0, this);
}
