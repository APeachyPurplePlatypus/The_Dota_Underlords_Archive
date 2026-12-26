// src: FUN_b3d230; owning class unknown (inventory tag CTransformScale3D@panorama)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwnerb3d230;
class CUnkOwnerb3d230 {
public:
    unsigned long long unk0;  // layout unknown
    float unk_8;  // +0x8; name unknown
    float unk_C;  // +0xC; name unknown
    float unk_10;  // +0x10; name unknown
    void* Call_FUN_ade670(void* arg1);
};
static_assert(offsetof(CUnkOwnerb3d230, unk_8) == 0x8, "CUnkOwnerb3d230::unk_8 offset");
static_assert(offsetof(CUnkOwnerb3d230, unk_C) == 0xC, "CUnkOwnerb3d230::unk_C offset");
static_assert(offsetof(CUnkOwnerb3d230, unk_10) == 0x10, "CUnkOwnerb3d230::unk_10 offset");
static_assert(offsetof(CUnkOwnerb3d230, unk_8) == 0x8, "CUnkOwnerb3d230::unk_8 offset");
static_assert(offsetof(CUnkOwnerb3d230, unk_C) == 0xC, "CUnkOwnerb3d230::unk_C offset");
static_assert(offsetof(CUnkOwnerb3d230, unk_10) == 0x10, "CUnkOwnerb3d230::unk_10 offset");
extern void FUN_ade670(void*, float, float, float);
void* CUnkOwnerb3d230::Call_FUN_ade670(void* arg1) {
    FUN_ade670(arg1, this->unk_8, this->unk_C, this->unk_10);
    return arg1;
}
