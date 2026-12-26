// src: guess - invoke float helper with primary flag/param and fallback to secondary when result is 0.0f (server.dll:0xbc86f0)
extern float QueryFloatPrimary(void* pA, void* pB, void* pC, float flParam, void* pCtx, bool bPrimary); // src: server.dll:0xbc7d20

// src: guess - try primary query then fallback query on zero result
float QueryFloatWithFallback(void* pA, void* pB, void* pC, float flPrimary, float flSecondary, void* pCtx) {
    float flRes = QueryFloatPrimary(pA, pB, pC, flPrimary, pCtx, true);
    if (flRes == 0.0f) {
        flRes = QueryFloatPrimary(pA, pB, pC, flSecondary, pCtx, false);
    }
    return flRes;
}