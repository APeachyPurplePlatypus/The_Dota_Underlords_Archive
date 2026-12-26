// src: FUN_17bee0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner17bee0;
class CUnkOwner17bee0 {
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
    void* unk_80;  // +0x80; name unknown
    unsigned char Call_FUN_943bc0_Then_FUN_182100(void* arg1, void* arg2);
};
static_assert(offsetof(CUnkOwner17bee0, unk_80) == 0x80, "CUnkOwner17bee0::unk_80 offset");
extern void FUN_943bc0(void*, void*, void*);
extern void FUN_182100(void*, void*);
unsigned char CUnkOwner17bee0::Call_FUN_943bc0_Then_FUN_182100(void* arg1, void* arg2) {
    FUN_943bc0(this, arg1, arg2);
    FUN_182100(this, this->unk_80);
    return 1;
}
