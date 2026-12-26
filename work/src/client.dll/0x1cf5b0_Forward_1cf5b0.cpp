// src: FUN_1cf5b0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner1cf5b0;
class CUnkOwner1cf5b0 {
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
    void* unk_68;  // +0x68; name unknown
    unsigned char Forward_1cf5b0();
};
static_assert(offsetof(CUnkOwner1cf5b0, unk_68) == 0x68, "CUnkOwner1cf5b0::unk_68 offset");
extern char g_Global_ad147c0;
extern "C" __declspec(dllimport) void ThreadShellExecuteEx(void*, void*, int, int);
unsigned char CUnkOwner1cf5b0::Forward_1cf5b0() {
    if (this->unk_68 == 0) {
        return 1;
    }
    ThreadShellExecuteEx(&g_Global_ad147c0, this->unk_68, 0, 0);
    return 1;
}
