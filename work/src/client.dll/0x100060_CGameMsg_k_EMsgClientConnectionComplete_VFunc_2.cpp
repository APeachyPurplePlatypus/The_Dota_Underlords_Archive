// src: FUN_100060; RTTI CGameMsg_k_EMsgClientConnectionComplete vtable slot 2
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CGameMsg_k_EMsgClientConnectionComplete {
public:
    void VFunc_2(void* arg1);
};

extern char g_unk_a1159bd0;
extern void FUN_66da10(void*, void*);
extern void* FUN_f8230();
extern void FUN_f9c40(void*);
void CGameMsg_k_EMsgClientConnectionComplete::VFunc_2(void* arg1) {
    FUN_66da10(&g_unk_a1159bd0, arg1);
    FUN_f9c40(FUN_f8230());
}
