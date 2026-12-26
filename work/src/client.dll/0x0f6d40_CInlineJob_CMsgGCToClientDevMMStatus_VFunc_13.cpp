// src: FUN_0f6d40; RTTI CInlineJob_CMsgGCToClientDevMMStatus vtable slot 13
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CInlineJob_CMsgGCToClientDevMMStatus {
public:
    void VFunc_13(void* arg1, void* arg2, void* arg3);
};

class CTargetObj1;
class CTargetObj1 {
public:
    unsigned long long unk0;  // vtable pointer slot; not in schema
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
    unsigned long long unk118;
    unsigned long long unk120;
    char m_sub_128;
};
extern CTargetObj1* g_Global_1131b80;
extern void FUN_3f4f70(void*, void*, void*, void*);
extern void FUN_17c640(void*);
void CInlineJob_CMsgGCToClientDevMMStatus::VFunc_13(void* arg1, void* arg2, void* arg3) {
    CTargetObj1* lg_1131b80 = g_Global_1131b80;
    if (lg_1131b80 != 0) {
        FUN_3f4f70(&lg_1131b80->m_sub_128, arg2, arg2, arg3);
        FUN_17c640(lg_1131b80);
        return;
    }
}
