// src: FUN_8b5720; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CTargetObj1;
class CTargetObj1 {
public:
    unsigned long long unk0;  // layout gap; not in schema
    unsigned long long unk8;
    unsigned long long unk10;
    int unk_18;  // +0x18; name unknown
    float unk_1C;  // +0x1C; name unknown
    unsigned char unk_20;  // +0x20; name unknown
    unsigned char unk21;  // layout gap; not in schema
    unsigned short unk22;
    int unk_24;  // +0x24; name unknown
};
static_assert(offsetof(CTargetObj1, unk_18) == 0x18, "CTargetObj1::unk_18 offset");
static_assert(offsetof(CTargetObj1, unk_1C) == 0x1C, "CTargetObj1::unk_1C offset");
static_assert(offsetof(CTargetObj1, unk_20) == 0x20, "CTargetObj1::unk_20 offset");
static_assert(offsetof(CTargetObj1, unk_24) == 0x24, "CTargetObj1::unk_24 offset");
static_assert(offsetof(CTargetObj1, unk_18) == 0x18, "CTargetObj1::unk_18 offset");
static_assert(offsetof(CTargetObj1, unk_1C) == 0x1C, "CTargetObj1::unk_1C offset");
static_assert(offsetof(CTargetObj1, unk_20) == 0x20, "CTargetObj1::unk_20 offset");
static_assert(offsetof(CTargetObj1, unk_24) == 0x24, "CTargetObj1::unk_24 offset");
extern void FUN_8b5030(void*, int, float, int, unsigned char, unsigned char);
void Call_FUN_8b5030(void* arg0, CTargetObj1* arg1) {
    FUN_8b5030(arg0, arg1->unk_18, arg1->unk_1C, arg1->unk_24, arg1->unk_20, 0);
    return;
}
