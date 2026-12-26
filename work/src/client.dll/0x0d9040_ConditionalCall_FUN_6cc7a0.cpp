// src: FUN_0d9040; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner0d9040;
class CUnkOwner0d9040 {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    char unk_28;  // +0x28; name unknown
    unsigned char unk29;  // layout unknown
    unsigned short unk2a;
    unsigned int unk2c;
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
    unsigned int unk98;
    unsigned char unk_9C;  // +0x9C; name unknown
    unsigned char ConditionalCall_FUN_6cc7a0(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CUnkOwner0d9040, unk_28) == 0x28, "CUnkOwner0d9040::unk_28 offset");
static_assert(offsetof(CUnkOwner0d9040, unk_9C) == 0x9C, "CUnkOwner0d9040::unk_9C offset");
extern char g_Global_a10af378;
extern void FUN_6cc7a0(void*, void*, void*, void*);
unsigned char CUnkOwner0d9040::ConditionalCall_FUN_6cc7a0(void* arg1, void* arg2, void* arg3) {
    if (this->unk_9C == 0) {
        return 1;
    }
    FUN_6cc7a0(&g_Global_a10af378, &this->unk_28, arg2, arg3);
    return 1;
}
