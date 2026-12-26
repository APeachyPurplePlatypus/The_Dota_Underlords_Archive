// src: guess - gather evaluation items and score via backend (server.dll:0xbd8cb0)
#include <stdint.h>
#include "source2/tier1/utlvector.h"

struct EvalResult {
    float m_flScore;     // +0x00
    uint32_t m_nFlags;   // +0x04
    uint64_t m_nData08;  // +0x08
    uint64_t m_nData10;  // +0x10
};

struct IEvalBackend;
struct EvalContext {
    CUtlVector<void*> m_vecItems; // +0x00
    IEvalBackend* m_pBackend;     // +0x18
    bool m_bFlag;                 // +0x20
};

struct IEvalBackend {
    virtual void Slot0() = 0;
    virtual EvalResult Evaluate(EvalContext* pCtx, int nMode) = 0; // slot 1 (+0x08)
};

class CEvaluator {
public:
    void GatherItems(void* pQuery, EvalContext* pCtx); // src: server.dll:0xbd9110
    bool EvaluateQuery(void* pQuery, EvalResult* pOutResult);

    void* m_pOwner;           // +0x00
    IEvalBackend* m_pBackend; // +0x08
};

// server.dll:0xbd8cb0
bool CEvaluator::EvaluateQuery(void* pQuery, EvalResult* pOutResult) {
    EvalContext ctx;
    ctx.m_pBackend = m_pBackend;
    ctx.m_bFlag = false;
    GatherItems(pQuery, &ctx);
    *pOutResult = m_pBackend->Evaluate(&ctx, 0);
    return pOutResult->m_flScore != -2147483648.0f && pOutResult->m_flScore > 0.0f;
}
