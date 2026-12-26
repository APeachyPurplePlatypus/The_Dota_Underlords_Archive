// src: FUN_85f120; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CTargetObj1;
class CTargetObj2;
class CObjFromVFunc_81;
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
    virtual void VFunc_36(void*, void*, float);
};
class CTargetObj2 {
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
    virtual CObjFromVFunc_81* VFunc_81();
};
class CObjFromVFunc_81 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual void VFunc_3();
    virtual void VFunc_4();
    virtual void VFunc_5();
    virtual void VFunc_6();
    virtual CObjFromVFunc_81* VFunc_7(void*, int);
};
extern CTargetObj1* g_Global_11a4588;
extern char g_Global_a12557a0;
extern float g_Global_ffb60d4;
extern CTargetObj2* g_Global_12b5fb8;
CObjFromVFunc_81* ConditionalForward_85f120(void* arg0, void* arg1, void* arg2) {
    g_Global_11a4588->VFunc_36(&g_Global_a12557a0, arg2, g_Global_ffb60d4);
    CObjFromVFunc_81* rv1 = g_Global_12b5fb8->VFunc_81();
    if (rv1 != 0) {
        return rv1->VFunc_7(arg2, 0);
    }
    return rv1;
}
