// flags: --profile valve --toolset 14.16; chained function (loop unswitched by hand)
// src: RTTI CWrappedVar<CWrappedInterpolatedVar<Vec>>, FUN_7e3860
struct CInterpSubVec { char d[8]; };
struct CInterpVarVec;
void EnableSlotVec(CInterpVarVec* pVar, int nSlot);
void DisableSlot(CInterpSubVec* pSub, int nSlot);
struct CInterpVarVec {
    char unk0[40];
    CInterpSubVec m_Sub;
    char unk30[48];
    bool m_bEnabled;
};
static_assert(__builtin_offsetof(CInterpVarVec, m_Sub) == 0x28, "layout");
static_assert(__builtin_offsetof(CInterpVarVec, m_bEnabled) == 0x60, "layout");
struct CInterpOwnerVec {
    char unk0[16];
    CInterpVarVec* m_pVar;
};
static_assert(__builtin_offsetof(CInterpOwnerVec, m_pVar) == 0x10, "layout");
class CWrappedVarVec {
public:
    virtual void v0();
    CInterpOwnerVec* m_pOwner;
    void SetEnabled(bool bEnabled);
};
void CWrappedVarVec::SetEnabled(bool bEnabled)
{
    CInterpVarVec* pVar = m_pOwner->m_pVar;
    if (pVar && pVar->m_bEnabled != bEnabled) {
        pVar->m_bEnabled = bEnabled;
        if (!bEnabled) {
            for (int i = 0; i < 2; i++)
                DisableSlot(&pVar->m_Sub, i);
        } else {
            for (int i = 0; i < 2; i++)
                EnableSlotVec(pVar, i);
        }
    }
}
