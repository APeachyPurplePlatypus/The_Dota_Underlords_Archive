// src: FUN_8dba50; RTTI C_EconItemView vtable slot 11
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CTargetObj1;
class C_EconItemView;
class CTargetObj1 {
public:
    unsigned long long unk0;  // vtable pointer slot; not in schema
    char m_sub_8;
};
class C_EconItemView {
public:
    unsigned long long unk0;  // vtable pointer slot; not in schema
    int m_iItemDefinitionIndex;
    int m_iEntityQuality;
    long long m_iEntityLevel;
    long long m_iItemID;
    int m_iAccountID;
    unsigned char m_iInventoryPosition[12];
    bool m_bInitialized;
    signed char m_nOverrideStyle;
    bool m_bIsStoreItem;
    bool m_bIsTradeItem;
    bool m_bHasComputedAttachedParticles;
    unsigned char m_bHasAttachedParticles[3];
    int m_iEntityQuantity;
    unsigned int m_unClientFlags;
    unsigned char m_unOverrideOrigin[16];
    void* m_pszGrayedOutReason;
    unsigned char m_AttributeList[128];
    void VFunc_11(void* arg1, void* arg2, void* arg3);
};
extern char g_Global_a10cea10;
extern char g_Global_a10ce9e0;
extern CTargetObj1* FUN_918b80(void*, void*, void*, void*);
extern void* FUN_914ca0(void*, int, int);
extern void FUN_c31050(void*, int, void*, void*, int);
void C_EconItemView::VFunc_11(void* arg1, void* arg2, void* arg3) {
    CTargetObj1* rv0 = FUN_918b80(this, arg1, arg2, arg3);
    void* rv1 = FUN_914ca0(&rv0->m_sub_8, this->m_iItemDefinitionIndex, 0);
    FUN_c31050(rv1, 0, &g_Global_a10cea10, &g_Global_a10ce9e0, 0);
    return;
}
