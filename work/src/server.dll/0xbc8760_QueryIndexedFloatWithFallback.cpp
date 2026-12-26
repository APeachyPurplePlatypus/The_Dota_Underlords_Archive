// src: guess - invoke indexed float helper with primary flag/param and fallback to secondary when result is 0.0f (server.dll:0xbc8760)
extern float QueryIndexedFloatPrimary(int nIndex, void* pA, void* pB, void* pC, float flParam, void* pCtx, bool bPrimary); // src: server.dll:0xbc7ed0

// src: guess - try indexed primary query then fallback query on zero result
float QueryIndexedFloatWithFallback(int nIndex, void* pA, void* pB, void* pC, float flPrimary, float flSecondary, void* pCtx) {
    float flRes = QueryIndexedFloatPrimary(nIndex, pA, pB, pC, flPrimary, pCtx, true);
    if (flRes == 0.0f) {
        flRes = QueryIndexedFloatPrimary(nIndex, pA, pB, pC, flSecondary, pCtx, false);
    }
    return flRes;
}