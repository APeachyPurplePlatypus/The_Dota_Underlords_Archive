// src: FUN_24b7d0; RTTI C_BodyComponentBaseAnimatingOverlay vtable slot 5
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class C_BodyComponentBaseAnimatingOverlay;
class CObjFromVFunc_3;
class C_BodyComponentBaseAnimatingOverlay {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual CObjFromVFunc_3* VFunc_3();
    unsigned char m_pSceneNode[24];
    unsigned char __m_pChainEntity[32];
    unsigned char m_skeletonInstance[1216];
    unsigned char __m_pChainEntity_500[32];
    unsigned char m_animationController[1208];
    unsigned char __m_pChainEntity_9d8[24];
    void VFunc_5(int arg1);
};
class CObjFromVFunc_3 {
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
    virtual void VFunc_23(int, int);
};
void C_BodyComponentBaseAnimatingOverlay::VFunc_5(int arg1) {
    this->VFunc_3()->VFunc_23(arg1, 1);
}
