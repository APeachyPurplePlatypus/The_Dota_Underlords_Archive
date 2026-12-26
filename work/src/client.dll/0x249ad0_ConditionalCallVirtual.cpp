// src: FUN_249ad0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner249ad0;
class CObjAt28;
class CUnkOwner249ad0 {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    CObjAt28* unk_28;  // +0x28; name unknown
    unsigned char unk_30;  // +0x30; name unknown
    unsigned char ConditionalCallVirtual(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CUnkOwner249ad0, unk_28) == 0x28, "CUnkOwner249ad0::unk_28 offset");
static_assert(offsetof(CUnkOwner249ad0, unk_30) == 0x30, "CUnkOwner249ad0::unk_30 offset");
class CObjAt28 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0(void*, void*, void*);
};
extern char g_Global_ad08df0;
unsigned char CUnkOwner249ad0::ConditionalCallVirtual(void* arg1, void* arg2, void* arg3) {
    if (this->unk_30 == 0) {
        return 1;
    }
    if (this->unk_28 == 0) {
        return 1;
    }
    this->unk_28->VFunc_0(arg1, &g_Global_ad08df0, arg3);
    return 1;
}
