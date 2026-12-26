// src: FUN_1b66d0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CUnkOwner1b66d0;
class CUnkOwner1b66d0 {
public:
    unsigned long long unk0;  // layout gap; not in schema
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
    void* unk_140;  // +0x140; name unknown
    unsigned char Call_FUN_f8230_Then_FUN_face0(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CUnkOwner1b66d0, unk_140) == 0x140, "CUnkOwner1b66d0::unk_140 offset");
extern float FUN_f8230(void*, void*, void*, void*);
extern void FUN_face0(float, void*);
unsigned char CUnkOwner1b66d0::Call_FUN_f8230_Then_FUN_face0(void* arg1, void* arg2, void* arg3) {
    float rv0 = FUN_f8230(this, arg1, arg2, arg3);
    FUN_face0(rv0, this->unk_140);
    return 1;
}
