// src: FUN_7ff7c0; owning class unknown (inventory tag C_DynamicPropClientside)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CTargetObj1;
class CTargetObj1 {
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
    int unk_58;  // +0x58; name unknown
};
static_assert(offsetof(CTargetObj1, unk_58) == 0x58, "CTargetObj1::unk_58 offset");
extern CTargetObj1* g_Global_11681f8;
extern void FUN_6e3cb0(void*, void*, void*, void*);
extern CTargetObj1* FUN_706210(void*);
CTargetObj1* ConditionalCall_FUN_6e3cb0_Then_FUN_706210(void* arg0, void* arg1, void* arg2, void* arg3) {
    FUN_6e3cb0(arg0, arg1, arg2, arg3);
    if (g_Global_11681f8->unk_58 != 0) {
        return g_Global_11681f8;
    }
    return FUN_706210(arg0);
}
