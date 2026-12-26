// src: FUN_85fc40; RTTI CBaseGameStats vtable slot 5
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CBaseGameStats;
class CBaseGameStats {
public:
    unsigned long long unk0;  // vtable pointer slot; not in schema
    unsigned int unk8;
    int unk_C;  // +0xC; name unknown
    void VFunc_5(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CBaseGameStats, unk_C) == 0xC, "CBaseGameStats::unk_C offset");
static_assert(offsetof(CBaseGameStats, unk_C) == 0xC, "CBaseGameStats::unk_C offset");
extern char g_Global_af28148;
extern char g_Global_af28180;
extern void FUN_85f9f0(void*, void*, int, void*);
extern void FUN_85f9f0(void*, void*);
void CBaseGameStats::VFunc_5(void* arg1, void* arg2, void* arg3) {
    FUN_85f9f0(this, &g_Global_af28148, this->unk_C, arg3);
    FUN_85f9f0(this, &g_Global_af28180);
}
