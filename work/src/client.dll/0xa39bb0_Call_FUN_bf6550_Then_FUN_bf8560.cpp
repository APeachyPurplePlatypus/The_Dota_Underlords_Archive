// src: FUN_a39bb0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwnera39bb0;
class CUnkOwnera39bb0 {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    char m_sub_30;
    void Call_FUN_bf6550_Then_FUN_bf8560(void* arg1, void* arg2, void* arg3);
};
extern char g_Global_ad2d744;
extern void FUN_bf6550(void*, void*, void*, void*);
extern void FUN_bf8560(void*, void*);
void CUnkOwnera39bb0::Call_FUN_bf6550_Then_FUN_bf8560(void* arg1, void* arg2, void* arg3) {
    FUN_bf6550(&this->m_sub_30, arg1, arg2, arg3);
    FUN_bf8560(&this->m_sub_30, &g_Global_ad2d744);
}
