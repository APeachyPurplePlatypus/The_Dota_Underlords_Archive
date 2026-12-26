// src: client.dll:0x6d26b0 (86 B); callee 0x6d1750; caller 0x6d0cb1 (rip_mem @ 0x6d16bb).
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>

struct DispatchContext_t {
    uint64_t m_aHeader[7]; // +0x00..+0x37 // RULE-EXCEPTION: filler-member, opaque context prefix
    uint64_t m_nFlags;     // +0x38 (bit 23 checked via 64-bit bt/test)
};
static_assert(offsetof(DispatchContext_t, m_nFlags) == 0x38, "m_nFlags offset");

class ITargetProvider {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53();
    virtual void* GetTarget(); // slot 54 (+0x1b0)
};

extern void DispatchEventHelper(void* pArg5, void* pArg1, void* pTarget, void* pArg4, DispatchContext_t* pCtx);

// src: guess - forward event dispatch to helper when flag bit 23 is clear (client.dll:0x6d26b0)
void DispatchIfFlagClear(void* pArg1, DispatchContext_t* pCtx, ITargetProvider* pProvider, void* pArg4, void* pArg5) {
    if ((pCtx->m_nFlags & 0x800000u) == 0) {
        void* pTarget = pProvider->GetTarget();
        DispatchEventHelper(pArg5, pArg1, pTarget, pArg4, pCtx);
    }
}
