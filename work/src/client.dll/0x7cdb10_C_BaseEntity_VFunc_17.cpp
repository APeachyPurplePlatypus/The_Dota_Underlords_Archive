// src: FUN_7cdb10; RTTI C_BaseEntity vtable slot 17
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class C_BaseEntity;
class CObjAt288;
class C_BaseEntity {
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
    virtual void VFunc_25();
    virtual void VFunc_26();
    virtual void VFunc_27();
    virtual void VFunc_28();
    virtual void VFunc_29();
    virtual void VFunc_30();
    virtual void VFunc_31();
    virtual void VFunc_32();
    virtual void VFunc_33();
    virtual void VFunc_34();
    virtual void VFunc_35();
    virtual void VFunc_36();
    virtual void VFunc_37();
    virtual void VFunc_38();
    virtual void VFunc_39();
    virtual void VFunc_40();
    virtual void VFunc_41();
    virtual void VFunc_42();
    virtual void VFunc_43();
    virtual void VFunc_44();
    virtual void VFunc_45();
    virtual void VFunc_46();
    virtual void VFunc_47();
    virtual void VFunc_48();
    virtual void VFunc_49();
    virtual void VFunc_50();
    virtual void VFunc_51();
    virtual void VFunc_52();
    virtual void VFunc_53();
    virtual void VFunc_54();
    virtual void VFunc_55();
    virtual void VFunc_56();
    virtual void VFunc_57();
    virtual void VFunc_58();
    virtual void VFunc_59();
    virtual void VFunc_60();
    virtual void VFunc_61();
    virtual void VFunc_62();
    virtual void VFunc_63();
    virtual void VFunc_64();
    virtual void VFunc_65();
    virtual void VFunc_66();
    virtual void VFunc_67();
    virtual void VFunc_68();
    virtual void VFunc_69();
    virtual void VFunc_70();
    virtual void VFunc_71();
    virtual void VFunc_72();
    virtual void VFunc_73();
    virtual void VFunc_74();
    virtual void VFunc_75();
    virtual void VFunc_76();
    virtual void VFunc_77();
    virtual void VFunc_78();
    virtual void VFunc_79();
    virtual void VFunc_80();
    virtual void VFunc_81();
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
    void VFunc_17(void* arg1, void* arg2, void* arg3);
};
static_assert(__builtin_offsetof(C_BaseEntity, m_CBodyComponent) == 0x48, "layout");
static_assert(__builtin_offsetof(C_BaseEntity, m_NetworkTransmitComponent) == 0x50, "layout");
static_assert(__builtin_offsetof(C_BaseEntity, m_sPredictionCopyComment) == 0x268, "layout");
static_assert(__builtin_offsetof(C_BaseEntity, m_nLastThinkTick) == 0x280, "layout");
static_assert(__builtin_offsetof(C_BaseEntity, m_pGameSceneNode) == 0x288, "layout");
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
    virtual void VFunc_8();
    virtual void VFunc_9();
    virtual void VFunc_10(int, void*, void*);
};
void C_BaseEntity::VFunc_17(void* arg1, void* arg2, void* arg3) {
    this->m_pGameSceneNode->VFunc_10(0xb, arg2, arg3);
    this->VFunc_81();
}
