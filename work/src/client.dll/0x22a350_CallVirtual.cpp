// src: FUN_22a350; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CObjAt28;
class CUnkOwner22a350;
class CObjAt8;
class CObjAt28 {
public:
    unsigned long long unk0;  // layout unknown
    CObjAt8* unk_8;  // +0x8; name unknown
};
static_assert(offsetof(CObjAt28, unk_8) == 0x8, "CObjAt28::unk_8 offset");
class CUnkOwner22a350 {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    CObjAt28* unk_28;  // +0x28; name unknown
    unsigned char CallVirtual(void* arg1, void* arg2);
};
static_assert(offsetof(CUnkOwner22a350, unk_28) == 0x28, "CUnkOwner22a350::unk_28 offset");
class CObjAt8 {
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
    virtual void VFunc_82();
    virtual void VFunc_83();
    virtual void VFunc_84();
    virtual void VFunc_85();
    virtual void VFunc_86();
    virtual void VFunc_87();
    virtual void VFunc_88();
    virtual void VFunc_89();
    virtual void VFunc_90();
    virtual void VFunc_91();
    virtual void VFunc_92();
    virtual void VFunc_93();
    virtual void VFunc_94();
    virtual void VFunc_95();
    virtual void VFunc_96();
    virtual void VFunc_97();
    virtual void VFunc_98();
    virtual void VFunc_99();
    virtual void VFunc_100();
    virtual void VFunc_101();
    virtual void VFunc_102();
    virtual void VFunc_103();
    virtual void VFunc_104();
    virtual void VFunc_105();
    virtual void VFunc_106();
    virtual void VFunc_107();
    virtual void VFunc_108();
    virtual void VFunc_109();
    virtual void VFunc_110();
    virtual void VFunc_111();
    virtual void VFunc_112();
    virtual void VFunc_113();
    virtual void VFunc_114();
    virtual void VFunc_115();
    virtual void VFunc_116();
    virtual void VFunc_117();
    virtual void VFunc_118();
    virtual void VFunc_119();
    virtual void VFunc_120();
    virtual void VFunc_121();
    virtual void VFunc_122();
    virtual void VFunc_123();
    virtual void VFunc_124();
    virtual void VFunc_125();
    virtual void VFunc_126();
    virtual void VFunc_127();
    virtual void VFunc_128();
    virtual void VFunc_129();
    virtual void VFunc_130();
    virtual void VFunc_131();
    virtual void VFunc_132();
    virtual void VFunc_133();
    virtual void VFunc_134();
    virtual void VFunc_135();
    virtual void VFunc_136(void*, void*);
};
extern char g_Global_ad4ca68;
unsigned char CUnkOwner22a350::CallVirtual(void* arg1, void* arg2) {
    this->unk_28->unk_8->VFunc_136(&g_Global_ad4ca68, arg2);
    return 1;
}
