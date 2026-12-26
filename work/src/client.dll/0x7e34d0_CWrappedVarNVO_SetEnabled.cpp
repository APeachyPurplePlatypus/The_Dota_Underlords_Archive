// flags: --profile valve --toolset 14.16; chained function (loop unswitched by hand)
// src: RTTI CWrappedVar<CWrappedInterpolatedVar<NVO>>, FUN_7e34d0
struct CInterpSubNVO { char d[8]; };
struct CInterpVarNVO;
void EnableSlotNVO(CInterpVarNVO* pVar, int nSlot);
void DisableSlot(CInterpSubNVO* pSub, int nSlot);
struct CInterpVarNVO {
    char unk0[208];
    CInterpSubNVO m_Sub;
    char unkd8[48];
    bool m_bEnabled;
};
static_assert(__builtin_offsetof(CInterpVarNVO, m_Sub) == 0xd0, "layout");
static_assert(__builtin_offsetof(CInterpVarNVO, m_bEnabled) == 0x108, "layout");
struct CInterpOwnerNVO {
    char unk0[96];
    CInterpVarNVO* m_pVar;
};
static_assert(__builtin_offsetof(CInterpOwnerNVO, m_pVar) == 0x60, "layout");
class CWrappedVarNVO {
public:
    virtual void v0();
    CInterpOwnerNVO* m_pOwner;
    void SetEnabled(bool bEnabled);
};
void CWrappedVarNVO::SetEnabled(bool bEnabled)
{
    CInterpVarNVO* pVar = m_pOwner->m_pVar;
    if (pVar && pVar->m_bEnabled != bEnabled) {
        pVar->m_bEnabled = bEnabled;
        if (!bEnabled) {
            for (int i = 0; i < 2; i++)
                DisableSlot(&pVar->m_Sub, i);
        } else {
            for (int i = 0; i < 2; i++)
                EnableSlotNVO(pVar, i);
        }
    }
}
