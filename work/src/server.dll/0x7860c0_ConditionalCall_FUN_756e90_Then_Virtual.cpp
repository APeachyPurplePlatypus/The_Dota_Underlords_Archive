// src: FUN_7860c0; owning class unknown (inventory tag CSkeletonInstance; stub shared by 2 vtables)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner7860c0;
class CObjAt3C0;
class CUnkOwner7860c0 {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    unsigned long long unk98;
    unsigned long long unka0;
    unsigned long long unka8;
    unsigned long long unkb0;
    unsigned long long unkb8;
    unsigned long long unkc0;
    unsigned long long unkc8;
    unsigned long long unkd0;
    unsigned long long unkd8;
    unsigned long long unke0;
    unsigned long long unke8;
    unsigned long long unkf0;
    unsigned long long unkf8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    unsigned long long unk128;
    unsigned long long unk130;
    unsigned long long unk138;
    unsigned long long unk140;
    unsigned long long unk148;
    unsigned long long unk150;
    unsigned long long unk158;
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned long long unk170;
    unsigned long long unk178;
    unsigned long long unk180;
    unsigned long long unk188;
    unsigned long long unk190;
    unsigned long long unk198;
    unsigned long long unk1a0;
    unsigned long long unk1a8;
    unsigned long long unk1b0;
    unsigned long long unk1b8;
    unsigned long long unk1c0;
    unsigned long long unk1c8;
    unsigned long long unk1d0;
    unsigned long long unk1d8;
    unsigned long long unk1e0;
    unsigned long long unk1e8;
    unsigned long long unk1f0;
    unsigned long long unk1f8;
    unsigned long long unk200;
    unsigned long long unk208;
    unsigned long long unk210;
    unsigned long long unk218;
    unsigned long long unk220;
    unsigned long long unk228;
    unsigned long long unk230;
    unsigned long long unk238;
    unsigned long long unk240;
    unsigned long long unk248;
    unsigned long long unk250;
    unsigned long long unk258;
    unsigned long long unk260;
    unsigned long long unk268;
    unsigned long long unk270;
    unsigned long long unk278;
    unsigned long long unk280;
    unsigned long long unk288;
    unsigned long long unk290;
    unsigned long long unk298;
    unsigned long long unk2a0;
    unsigned long long unk2a8;
    unsigned long long unk2b0;
    unsigned long long unk2b8;
    unsigned long long unk2c0;
    unsigned long long unk2c8;
    unsigned long long unk2d0;
    unsigned long long unk2d8;
    unsigned long long unk2e0;
    unsigned long long unk2e8;
    unsigned long long unk2f0;
    unsigned long long unk2f8;
    unsigned long long unk300;
    unsigned long long unk308;
    unsigned long long unk310;
    unsigned long long unk318;
    unsigned long long unk320;
    unsigned long long unk328;
    unsigned long long unk330;
    unsigned long long unk338;
    unsigned long long unk340;
    unsigned long long unk348;
    unsigned long long unk350;
    unsigned long long unk358;
    unsigned long long unk360;
    unsigned long long unk368;
    unsigned long long unk370;
    unsigned long long unk378;
    unsigned long long unk380;
    unsigned long long unk388;
    unsigned long long unk390;
    unsigned long long unk398;
    unsigned long long unk3a0;
    unsigned long long unk3a8;
    unsigned long long unk3b0;
    unsigned long long unk3b8;
    CObjAt3C0* unk_3C0;  // +0x3C0; name unknown
    void ConditionalCall_FUN_756e90_Then_Virtual(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CUnkOwner7860c0, unk_3C0) == 0x3C0, "CUnkOwner7860c0::unk_3C0 offset");
static_assert(offsetof(CUnkOwner7860c0, unk_3C0) == 0x3C0, "CUnkOwner7860c0::unk_3C0 offset");
class CObjAt3C0 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual void VFunc_3(void*);
};
extern void FUN_756e90(void*, void*, void*, void*);
void CUnkOwner7860c0::ConditionalCall_FUN_756e90_Then_Virtual(void* arg1, void* arg2, void* arg3) {
    FUN_756e90(this, arg1, arg2, arg3);
    if (this->unk_3C0 == 0) {
        return;
    }
    this->unk_3C0->VFunc_3(arg2);
    return;
}
