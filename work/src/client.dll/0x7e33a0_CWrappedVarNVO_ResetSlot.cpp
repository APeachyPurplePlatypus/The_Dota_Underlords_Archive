// flags: --profile valve --toolset 14.16; chained function
// src: RTTI CWrappedVar<CWrappedInterpolatedVar<NVO>>, FUN_7e33a0
struct CInterpSubNVO {
    virtual void s0();
    virtual void s1();
    virtual void Invalidate(int i);
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void SetSlot(int i, bool b);
};
struct CInterpVarNVO {
    char unk0[200];
    float m_Weights[2];
    CInterpSubNVO m_Sub;
};
static_assert(__builtin_offsetof(CInterpVarNVO, m_Weights) == 0xc8, "layout");
static_assert(__builtin_offsetof(CInterpVarNVO, m_Sub) == 0xd0, "layout");
struct CInterpOwnerNVO {
    char unk0[96];
    CInterpVarNVO* m_pVar;
};
static_assert(__builtin_offsetof(CInterpOwnerNVO, m_pVar) == 0x60, "layout");
class CWrappedVarNVO {
public:
    virtual void v0();
    CInterpOwnerNVO* m_pOwner;
    void ResetSlot(int nSlot);
};
void CWrappedVarNVO::ResetSlot(int nSlot)
{
    CInterpVarNVO* pVar = m_pOwner->m_pVar;
    if (pVar) {
        long long i = nSlot;
        pVar->m_Sub.Invalidate(nSlot);
        pVar->m_Weights[i] = -1.0f;
        pVar->m_Sub.SetSlot(nSlot, true);
    }
}
