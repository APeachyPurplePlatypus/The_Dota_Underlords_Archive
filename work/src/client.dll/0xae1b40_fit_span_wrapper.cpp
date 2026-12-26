// src: guess - Wrapper forwarding to fit solver with zeroed threshold/count params (client.dll:0xae1b40, server.dll:0xb92ac0)
// Canonical mathlib recipe: --profile valve --toolset 14.29.30148 -- /fp:fast /Iwork/include
#include "source2/mathlib_types.h"

struct FitSpanResult_t;
struct FitSpanParams_t {
    float flThreshold;
    int nCount;
    int nFlags;
    Vector vecOrigin;
};
static_assert(sizeof(FitSpanParams_t) == 0x18, "FitSpanParams_t size");

extern void ComputeFitSpanInternal(
    FitSpanResult_t* out,
    const void* a,
    const void* b,
    const void* c,
    const void* d,
    const FitSpanParams_t* params,
    int flags
);

// src: guess - Default-initialize FitSpanParams_t threshold/count and forward to solver
FitSpanResult_t* ComputeFitSpan(
    FitSpanResult_t* out,
    const void* a,
    const void* b,
    const void* c,
    const void* d,
    int flags
) {
    FitSpanParams_t params;
    params.flThreshold = 0.0f;
    params.nCount = 0;
    ComputeFitSpanInternal(out, a, b, c, d, &params, flags);
    return out;
}
