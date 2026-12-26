// src: FUN_9dabc0; owning class unknown (stub shared by 1 vtables)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CTargetObj1;
class CUnkOwner9dabc0;
class CTargetObj1 {
public:
    unsigned long long unk0;  // layout gap; not in schema
    char m_sub_8;
};
class CUnkOwner9dabc0 {
public:
    unsigned long long unk0;  // layout gap; not in schema
    int unk_8;  // +0x8; name unknown
    void Forward_9dabc0(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CUnkOwner9dabc0, unk_8) == 0x8, "CUnkOwner9dabc0::unk_8 offset");
static_assert(offsetof(CUnkOwner9dabc0, unk_8) == 0x8, "CUnkOwner9dabc0::unk_8 offset");
extern char g_Global_a1229c98;
extern char g_Global_a1229cf8;
extern CTargetObj1* FUN_9c05d0(void*, void*, void*, void*);
extern void* FUN_9bc5c0(void*, int, int);
extern void FUN_c0593c(void*, int, void*, void*, int);
void CUnkOwner9dabc0::Forward_9dabc0(void* arg1, void* arg2, void* arg3) {
    CTargetObj1* rv0 = FUN_9c05d0(this, arg1, arg2, arg3);
    void* rv1 = FUN_9bc5c0(&rv0->m_sub_8, this->unk_8, 0);
    FUN_c0593c(rv1, 0, &g_Global_a1229c98, &g_Global_a1229cf8, 0);
    return;
}
