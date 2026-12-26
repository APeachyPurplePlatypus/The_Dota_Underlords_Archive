#pragma once
// src: RTTI (.?AV?$CInterpolatedVarProcedural@VCCompositeParentSpaceState@@@@ in client.dll);
//      disasm client.dll:0x779bb0 (97 B, Track B legacy src=None rebind);
//      reads frozen source2/interpolated_var.h read-only.
// Canonical Source 2 CInterpolatedVarProcedural<T> header (client.dll).

#include <stddef.h>
#include <stdint.h>

#include "source2/interpolated_var.h"

struct CCompositeParentSpaceState;
extern void CopyCompositeParentSpaceState(CCompositeParentSpaceState* pSrc,
                                          CCompositeParentSpaceState* pOut); // src: client.dll:0x7662f0

static inline void InvokeInterpLerpCopy(CInterpolationLerpFuncs* pFuncs, void* pValue, int nCount, void* pVar) {
    pFuncs->m_pfnCopy(pFuncs->m_pContext, pValue, nCount, pVar);
}

template <typename T>
class CInterpolatedVarProcedural
    : public CInterpolatedVarArrayBase<T, false, true, CGlobalInterpolationLerpFuncs<T>> {
public:
    virtual void v55();
    virtual void v56();
    virtual void v57();

    // src: guess - slot 58 returns the default callback for this procedural type.
    virtual CInterpolationLerpFuncs* GetDefaultLerpFuncs() {
        static CInterpolationLerpFuncs funcs;
        return &funcs;
    }

    T* SampleCurrentState(T* pOut) {
        InvokeInterpLerpCopy(this->GetLerpFuncs(), this->m_pValue, this->m_nMaxCountBits & 0x3f, this);
        CopyCompositeParentSpaceState(this->m_pValue, pOut);
        return pOut;
    }
};
static_assert(offsetof(CInterpolatedVarProcedural<CCompositeParentSpaceState>, m_pValue) == 0x08, "m_pValue");
static_assert(offsetof(CInterpolatedVarProcedural<CCompositeParentSpaceState>, m_nType) == 0x20, "m_nType");
