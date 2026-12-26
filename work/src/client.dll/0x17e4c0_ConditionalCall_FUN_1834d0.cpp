// src: FUN_17e4c0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner17e4c0;
class CObjAtA0;
class CUnkOwner17e4c0 {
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
    CObjAtA0* unk_A0;  // +0xA0; name unknown
    unsigned char ConditionalCall_FUN_1834d0();
};
static_assert(offsetof(CUnkOwner17e4c0, unk_A0) == 0xA0, "CUnkOwner17e4c0::unk_A0 offset");
class CObjAtA0 {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    int unk_30;  // +0x30; name unknown
    int unk_34;  // +0x34; name unknown
    int unk_38;  // +0x38; name unknown
};
static_assert(offsetof(CObjAtA0, unk_30) == 0x30, "CObjAtA0::unk_30 offset");
static_assert(offsetof(CObjAtA0, unk_34) == 0x34, "CObjAtA0::unk_34 offset");
static_assert(offsetof(CObjAtA0, unk_38) == 0x38, "CObjAtA0::unk_38 offset");
extern void FUN_1834d0(void*, int, int, int);
unsigned char CUnkOwner17e4c0::ConditionalCall_FUN_1834d0() {
    if (this->unk_A0 == 0) {
        return 1;
    }
    FUN_1834d0(this, this->unk_A0->unk_30, this->unk_A0->unk_34, this->unk_A0->unk_38);
    return 1;
}
