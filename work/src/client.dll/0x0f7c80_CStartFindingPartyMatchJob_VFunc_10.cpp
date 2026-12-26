// src: FUN_0f7c80; RTTI CStartFindingPartyMatchJob vtable slot 10
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CStartFindingPartyMatchJob {
public:
    unsigned char VFunc_10();
};

class CTargetObj1;
class CTargetObj1 {
public:
    unsigned long long unk0;  // vtable pointer slot; not in schema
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
    void* unk_90;  // +0x90; name unknown
};
static_assert(offsetof(CTargetObj1, unk_90) == 0x90, "CTargetObj1::unk_90 offset");
extern CTargetObj1* g_Global_11574b8;
extern unsigned char FUN_f7cc0(void*, void*);
extern void* FUN_f8230();
extern void FUN_f83b0(void*);
unsigned char CStartFindingPartyMatchJob::VFunc_10() {
    if (g_Global_11574b8 == 0) {
        return 1;
    }
    if (FUN_f7cc0(this, g_Global_11574b8->unk_90) != 0) {
        return 1;
    }
    FUN_f83b0(FUN_f8230());
    return 1;
}
