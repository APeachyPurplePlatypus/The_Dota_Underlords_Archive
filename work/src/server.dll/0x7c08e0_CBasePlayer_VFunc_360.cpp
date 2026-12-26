// src: FUN_7c08e0; RTTI CBasePlayer vtable slot 360
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CBasePlayer {
public:
    int VFunc_360(void* arg1, void* arg2);
};

class CTargetObj1;
class CTargetObj1 {
public:
    unsigned long long unk0;  // vtable pointer slot; not in schema
    unsigned int unk8;
    int unk_C;  // +0xC; name unknown
};
static_assert(offsetof(CTargetObj1, unk_C) == 0xC, "CTargetObj1::unk_C offset");
static_assert(offsetof(CTargetObj1, unk_C) == 0xC, "CTargetObj1::unk_C offset");
extern CTargetObj1* FUN_7c0670(void*, void*, void*);
int CBasePlayer::VFunc_360(void* arg1, void* arg2) {
    if (arg1 != 0) {
        CTargetObj1* rv0 = FUN_7c0670(this, arg1, arg2);
        return rv0->unk_C;
    }
    return 4;
}
