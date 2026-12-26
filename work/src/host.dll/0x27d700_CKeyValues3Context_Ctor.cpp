// src: kv3lib/kv3context.cpp (`host.dll:0x27d700..0x27d790`, CKeyValues3Context::CKeyValues3Context(), 144 B)
// Reconstructed Source 2 Translation Unit: CKeyValues3Context::CKeyValues3Context().
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, flags=["/Iwork/include"]).

#include "source2/tier1/kv3_context.h"

CKeyValues3Context::CKeyValues3Context() // src: host.dll:0x27d700 (144 B)
    : CKeyValues3ContextBase(this) {
    const void* pCluster = &m_InlineCluster;
    CKV3ContextSlot* pSlot = AllocRootSlot();
    pSlot->InitInCluster(pCluster);
    m_nContextFlags &= ~3u;
}
