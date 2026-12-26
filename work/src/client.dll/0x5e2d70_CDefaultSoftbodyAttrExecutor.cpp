// src: RTTI (.?AVCDefaultSoftbodyAttrExecutor@@ in client.dll:0x5e2d70)
// Reconstructed Source 2 CDefaultSoftbodyAttrExecutor::ApplySpringAttr.

#include "../../include/source2/client_softbody_attr_executor.h"

static inline uint32_t MakeSoftbodyStringToken(const char* pszName) {
    uint32_t nHash;
    if (pszName[0]) {
        nHash = SoftbodyMurmurHash2LowerCase(pszName, 0x31415926u);
        if (g_bSoftbodyRegisterStringTokens) {
            RegisterStringToken(nHash, pszName, false, true);
        }
    } else {
        nHash = 0;
    }
    return nHash;
}

// client.dll:0x5e2d70 (214 B)
void CDefaultSoftbodyAttrExecutor::ApplySpringAttr(float flA, float flB, float flC, const char* pszBone) {
    uint32_t nToken = MakeSoftbodyStringToken(pszBone);
    if (m_nFlags & 0x80u) {
        flC = flC * (flC * flC);
    }
    m_pTarget->SetSoftbodyAttr(1, 0.0f, flC, flB, nToken);
    m_pTarget->SetSoftbodyAttr(1, flA, 0.0f, flB, nToken);
}
