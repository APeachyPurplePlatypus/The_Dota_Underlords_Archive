// flags: --profile valve --toolset 14.16; chained function
// src: RTTI C_EconWearable, FUN_7d59e0
struct CItemTarget { virtual void v0(); };
struct CItemSubsystem {
    char unk0[0x3c0];
    CItemTarget* m_pTarget;
};
static_assert(__builtin_offsetof(CItemSubsystem, m_pTarget) == 0x3c0, "layout");
struct CItemOwner {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual CItemSubsystem* GetSubsystem();
};
struct CItemDef { char unk0[0x28]; int m_nID; };
static_assert(__builtin_offsetof(CItemDef, m_nID) == 0x28, "layout");
struct CItemHandler {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual void Apply(int id, int flags);
};
class C_EconWearable {
public:
    char unk0[0x288];
    CItemOwner* m_pOwner;
    bool Equip(CItemDef* pDef, void* pA, void* pB);
};
static_assert(__builtin_offsetof(C_EconWearable, m_pOwner) == 0x288, "layout");
bool C_EconWearable::Equip(CItemDef* pDef, void* pA, void* pB)
{
    if (!pDef || !pB || !pA)
        return false;
    CItemOwner* pOwner = m_pOwner;
    int id = pDef->m_nID;
    CItemSubsystem* pSub = pOwner->GetSubsystem();
    CItemHandler* pHandler = pSub ? (CItemHandler*)pSub->m_pTarget : 0;
    pHandler->Apply(id, 0);
    return true;
}
