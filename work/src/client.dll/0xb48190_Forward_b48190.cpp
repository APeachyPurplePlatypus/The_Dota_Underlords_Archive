// src: FUN_b48190; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CUnkOwnerb48190;
class CUnkOwnerb48190 {
public:
    unsigned long long unk0;  // layout gap; not in schema
    unsigned long long unk8;
    unsigned char unk_10;  // +0x10; name unknown
    unsigned char unk_11;  // +0x11; name unknown
    void Forward_b48190(void* arg1);
};
static_assert(offsetof(CUnkOwnerb48190, unk_10) == 0x10, "CUnkOwnerb48190::unk_10 offset");
static_assert(offsetof(CUnkOwnerb48190, unk_11) == 0x11, "CUnkOwnerb48190::unk_11 offset");
static_assert(offsetof(CUnkOwnerb48190, unk_10) == 0x10, "CUnkOwnerb48190::unk_10 offset");
static_assert(offsetof(CUnkOwnerb48190, unk_11) == 0x11, "CUnkOwnerb48190::unk_11 offset");
extern char g_Global_ad58fc4;
extern void* FUN_b3d540(int, void*);
extern void* FUN_b3d450(int);
extern void FUN_a9ddd0(void*, void*, void*, void*);
void CUnkOwnerb48190::Forward_b48190(void* arg1) {
    void* rv0 = FUN_b3d540(this->unk_11, arg1);
    FUN_a9ddd0(arg1, &g_Global_ad58fc4, FUN_b3d450(this->unk_10), rv0);
}
