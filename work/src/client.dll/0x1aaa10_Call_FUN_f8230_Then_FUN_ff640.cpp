// src: FUN_1aaa10; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner1aaa10;
class CUnkOwner1aaa10 {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    void* unk_20;  // +0x20; name unknown
    unsigned char Call_FUN_f8230_Then_FUN_ff640(void* arg1, void* arg2);
};
static_assert(offsetof(CUnkOwner1aaa10, unk_20) == 0x20, "CUnkOwner1aaa10::unk_20 offset");
extern void* FUN_f8230(void*, void*, void*);
extern void FUN_ff640(void*, void*);
unsigned char CUnkOwner1aaa10::Call_FUN_f8230_Then_FUN_ff640(void* arg1, void* arg2) {
    void* rv0 = FUN_f8230(this, arg1, arg2);
    FUN_ff640(rv0, this->unk_20);
    return 1;
}
