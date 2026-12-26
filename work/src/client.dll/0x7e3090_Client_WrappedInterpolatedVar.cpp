// src: RTTI (.?AV?$CWrappedVar@V?$CWrappedInterpolatedVar@VCNetworkViewOffsetVector@@@@@@,
//            .?AV?$CWrappedVar@V?$CWrappedInterpolatedVar@VVector@@@@@@ in client.dll)
//      schema (work/schemas/client.dll.json: CNetworkViewOffsetVector 96 B, CNetworkVarChainer 24 B)
//      disasm client.dll:0x7e3090..0x7e3830 (12 roots / 24 .pdata rows, 1,145 B)
//      reads client_entities.h 100% read-only.
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_wrapped_interpolated_var.h"

// client.dll:0x7e34a0 (NVO, 39 B) & 0x7e3830 (Vector, 37 B)
template <typename TWrapped>
CInterpHistoryHandle CWrappedVar<TWrapped>::GetDebugSymbol() {
    return m_pVar->m_pStorage->m_Var.GetDebugSymbol();
}

// client.dll:0x7e3440 (NVO, 68 B)
template <typename TWrapped>
bool CWrappedVar<TWrapped>::CopyFrom(CWrappedVar<TWrapped>* pOther) {
    return GetCore()->CopyFrom(pOther->GetCore());
}

// client.dll:0x7e3410 (NVO, 43 B) & 0x7e37f0 (Vector, 41 B)
template <typename TWrapped>
bool CWrappedVar<TWrapped>::NeedsInterpolation(float flCurrentTime) {
    return !m_pVar->m_pStorage->m_Var.Interpolate(0, flCurrentTime);
}

// client.dll:0x7e3280 (NVO, 222 B, 5 .pdata rows)
template <typename TWrapped>
void CWrappedVar<TWrapped>::SetInterpolationAmount(bool bFlag, int32_t nMode) {
    auto* pStorage = m_pVar->m_pStorage;
    if (pStorage) {
        bool bHadHistory[2];
        for (int32_t i = 0; i < 2; ++i) {
            bHadHistory[i] = pStorage->m_Var.HasHistory(i);
            if (bHadHistory[i]) {
                pStorage->m_Var.SaveHistory(i);
            }
        }
        pStorage->m_Var.SetInterpolationAmount(bFlag, nMode);
        for (int32_t i = 0; i < 2; ++i) {
            if (bHadHistory[i]) {
                if (i == 0 || (i == 1 && (pStorage->m_Var.m_nInterpFlags & 0x20) != 0)) {
                    pStorage->ApplyLatchSlot(i);
                }
            }
        }
    }
}

// client.dll:0x7e31a0 (NVO, 118 B, 3 .pdata rows) & 0x7e3670 (Vector, 115 B, 3 .pdata rows)
template <typename TWrapped>
void CWrappedVar<TWrapped>::RestoreToCurrentContext() {
    m_pVar->RestoreToCurrentContext();
}

// client.dll:0x7e30f0 (NVO, 169 B, 3 .pdata rows) & 0x7e35c0 (Vector, 173 B, 3 .pdata rows)
template <typename TWrapped>
void CWrappedVar<TWrapped>::Reset() {
    if (m_pVar->m_pStorage) {
        m_pVar->m_pStorage->ResetAll();
    }
}

// client.dll:0x7e3090 (NVO, 62 B) & 0x7e3560 (Vector, 60 B)
template <typename TWrapped>
CInterpHistoryHandle CWrappedVar<TWrapped>::GetHistoryHandle() {
    auto* pStorage = m_pVar->m_pStorage;
    if (pStorage) {
        return pStorage->m_Var.GetHistoryHandle();
    }
    return CInterpHistoryHandle();
}

// Explicit template instantiations for the 12 shipped open client.dll slots
template CInterpHistoryHandle CWrappedVar<CWrappedInterpolatedVar<CNetworkViewOffsetVector>>::GetHistoryHandle();
template void CWrappedVar<CWrappedInterpolatedVar<CNetworkViewOffsetVector>>::Reset();
template void CWrappedVar<CWrappedInterpolatedVar<CNetworkViewOffsetVector>>::RestoreToCurrentContext();
template void CWrappedVar<CWrappedInterpolatedVar<CNetworkViewOffsetVector>>::SetInterpolationAmount(bool, int32_t);
template bool CWrappedVar<CWrappedInterpolatedVar<CNetworkViewOffsetVector>>::NeedsInterpolation(float);
template bool CWrappedVar<CWrappedInterpolatedVar<CNetworkViewOffsetVector>>::CopyFrom(CWrappedVar<CWrappedInterpolatedVar<CNetworkViewOffsetVector>>*);
template CInterpHistoryHandle CWrappedVar<CWrappedInterpolatedVar<CNetworkViewOffsetVector>>::GetDebugSymbol();

template CInterpHistoryHandle CWrappedVar<CWrappedInterpolatedVar<Vector>>::GetHistoryHandle();
template void CWrappedVar<CWrappedInterpolatedVar<Vector>>::Reset();
template void CWrappedVar<CWrappedInterpolatedVar<Vector>>::RestoreToCurrentContext();
template bool CWrappedVar<CWrappedInterpolatedVar<Vector>>::NeedsInterpolation(float);
template CInterpHistoryHandle CWrappedVar<CWrappedInterpolatedVar<Vector>>::GetDebugSymbol();
