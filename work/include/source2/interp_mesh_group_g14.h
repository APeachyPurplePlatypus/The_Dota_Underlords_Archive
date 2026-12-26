#pragma once
// src: RTTI (.?AV?$CInterpolatedVarArrayBase@UMeshGroupMaskInfo_t@@$0A@$00V?$CGlobalInterpolationLerpFuncs@UMeshGroupMaskInfo_t@@@@ in server.dll & client.dll);
//      disasm server.dll:0x7a9de0 / client.dll:0x79bcb0 (116 B x2, str "MeshGroupMasp : %llx");
//      reads frozen source2/interpolated_var.h read-only.
// Canonical Source 2 CInterpolatedVarArrayBase<MeshGroupMaskInfo_t> procedural format helper header.

#include <stddef.h>
#include <stdint.h>

#include "source2/interpolated_var.h"

struct MeshGroupMaskValue_t {
    uint64_t m_nMask;
};
static_assert(sizeof(MeshGroupMaskValue_t) == 8, "MeshGroupMaskValue_t size");

static inline void InvokeMeshGroupLerpCopy(CInterpolationLerpFuncs* pFuncs, void* pValue, int nCount, void* pVar) {
    pFuncs->m_pfnCopy(pFuncs->m_pContext, pValue, nCount, pVar);
}

class CMeshGroupMaskInterpVar
    : public CInterpolatedVarArrayBase<MeshGroupMaskValue_t, false, true, CGlobalInterpolationLerpFuncs<MeshGroupMaskValue_t>> {
public:
    CInterpUtlString FormatLatestValue() { // src: server.dll:0x7a9de0, client.dll:0x79bcb0 (116 B x2)
        InvokeMeshGroupLerpCopy(GetLerpFuncs(), m_pValue, m_nMaxCountBits & 0x3f, this);
        const MeshGroupMaskValue_t* pVal = m_pValue;
        CInterpUtlString out;
        out.Format("MeshGroupMasp : %llx", pVal->m_nMask);
        return out;
    }
};
