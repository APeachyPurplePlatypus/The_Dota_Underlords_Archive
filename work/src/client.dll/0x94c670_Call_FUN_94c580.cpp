// src: FUN_94c670; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner94c670;
class CUnkOwner94c670 {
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
    unsigned long long unka0;
    unsigned long long unka8;
    unsigned long long unkb0;
    unsigned long long unkb8;
    unsigned long long unkc0;
    unsigned long long unkc8;
    unsigned long long unkd0;
    unsigned long long unkd8;
    unsigned long long unke0;
    unsigned long long unke8;
    unsigned long long unkf0;
    unsigned long long unkf8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned char unk118;
    unsigned char unk_119;  // +0x119; name unknown
    void Call_FUN_94c580(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CUnkOwner94c670, unk_119) == 0x119, "CUnkOwner94c670::unk_119 offset");
static_assert(offsetof(CUnkOwner94c670, unk_119) == 0x119, "CUnkOwner94c670::unk_119 offset");
extern char g_Global_aebf0f0;
extern void FUN_94c580(void*, void*, void*, void*);
extern "C" __declspec(dllimport) void Msg(void*, int);
void CUnkOwner94c670::Call_FUN_94c580(void* arg1, void* arg2, void* arg3) {
    FUN_94c580(this, arg1, arg2, arg3);
    Msg(&g_Global_aebf0f0, this->unk_119);
}
