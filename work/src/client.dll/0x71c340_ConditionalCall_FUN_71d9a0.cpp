// src: FUN_71c340; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CTargetObj1;
class CUnkOwner71c340;
class CTargetObj1 {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    int unk_28;  // +0x28; name unknown
    int unk_2C;  // +0x2C; name unknown
};
static_assert(offsetof(CTargetObj1, unk_28) == 0x28, "CTargetObj1::unk_28 offset");
static_assert(offsetof(CTargetObj1, unk_2C) == 0x2C, "CTargetObj1::unk_2C offset");
class CUnkOwner71c340 {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    void* unk_10;  // +0x10; name unknown
    int ConditionalCall_FUN_71d9a0(void* arg1, CTargetObj1* arg2, void* arg3);
};
static_assert(offsetof(CUnkOwner71c340, unk_10) == 0x10, "CUnkOwner71c340::unk_10 offset");
extern void FUN_71d9a0(void*, void*, void*, void*);
int CUnkOwner71c340::ConditionalCall_FUN_71d9a0(void* arg1, CTargetObj1* arg2, void* arg3) {
    if (arg2->unk_2C != 3) {
        return 0;
    }
    if (arg2->unk_28 != 3) {
        return 0;
    }
    FUN_71d9a0(this->unk_10, arg2, arg2, arg3);
    return 1;
}
