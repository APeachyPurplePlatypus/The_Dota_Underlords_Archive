#pragma once
// Entries in the history of an interpolated variable.
// src: public Source SDK interpolatedvar.h (AddToHead); client.dll:0x258870, 0x258b70 and the instances for the other values.
// CHistoryRingBuffer::WrapIndex returns size_t: only the shipped address calculations show it, no second source does.
#include "source2/interpolated_var.h"

extern float g_flTickInterval;                   // client.dll:0x10a2cc8
#define EXTRA_INTERPOLATION_HISTORY_STORED 0.05f // public SDK, client.dll:0xecea20
extern int32_t g_nLastSimulationTicks[][2]; // client.dll:0x1181898

template <typename T, bool A, bool P, typename L>
int CInterpolatedVarArrayBase<T, A, P, L>::FillGap(int nMode, int nTick, int nIndex) {
    CHistoryRingBuffer<T>* pHistory = GetHistory(nMode);
    int nGapTicks = pHistory->m_nGapTicks;
    if (nGapTicks <= 0 || pHistory->Count() <= nIndex + 1)
        return nIndex;

    int nTickIndex = this->GetSimulationTickIndex();
    int nSimulationTick = g_nLastSimulationTicks[nMode][nTickIndex];
    if (nSimulationTick <= 0 || nTick <= nSimulationTick)
        return nIndex;

    int nPreviousTick = pHistory->Entry(nIndex + 1).m_nTick;
    if (nPreviousTick >= nSimulationTick || nPreviousTick >= nTick - nGapTicks)
        return nIndex;

    int nNewEntries = this->v09(1) ? 1 : 2;
    pHistory->EnsureCapacity(pHistory->Count() + nNewEntries);
    const T* pPreviousValues = pHistory->Values(nIndex + 1);
    for (int i = 0; i < nNewEntries; ++i) {
        pHistory->Set(nIndex, nSimulationTick, pPreviousValues);
        pHistory->InsertBefore(nIndex);
    }
    return nIndex;
}

template <typename T, bool A, bool P, typename L>
void CInterpolatedVarArrayBase<T, A, P, L>::AddToHead(int nMode, int nTick, const T* pValue, bool bFlushNewer) {
    CHistoryRingBuffer<T>* pHistory = GetHistory(nMode);
    while (pHistory->Count() && pHistory->Entry(0).m_nTick >= nTick)
        pHistory->RemoveHead();
    int nIndex = pHistory->AddToHead();
    nIndex = FillGap(nMode, nTick, nIndex);
    pHistory->Set(nIndex, nTick, pValue);
}

template <typename T, bool A, bool P, typename L>
void CInterpolatedVarArrayBase<T, A, P, L>::GetHistoryValue(int nMode, int nIndex, T* pOut, int* pTick) {
    CHistoryRingBuffer<T>* pHistory = GetHistory(nMode);
    int nTickIndex = this->GetSimulationTickIndex();
    int nSimulationTick = g_nLastSimulationTicks[nMode][nTickIndex];
    if (!pHistory || nIndex < 0 || nIndex >= pHistory->Count()) {
        this->CopyToOutput(pOut);
        *pTick = nSimulationTick;
        return;
    }
    *pTick = pHistory->Entry(nIndex).m_nTick;
    if (nIndex == 0 && nSimulationTick > 0)
        *pTick = *pTick < nSimulationTick - pHistory->m_nGapTicks ? nSimulationTick : *pTick;
    const T* pValues = pHistory->Values(nIndex);
    int nCount = m_nMaxCountBits & 0x3F;
    if (m_nType & 0x40) {
        memcpy(pOut, pValues, nCount * sizeof(T));
    } else {
        for (int i = 0; i < nCount; ++i)
            pOut[i] = pValues[i];
    }
}

template <typename T>
void CHistoryRingBuffer<T>::GetEntry(int nIndex, InterpSampleEntry_t* pEntry) const {
    size_t nPosition = WrapIndex(m_nHeadIdx + nIndex);
    pEntry->m_nTick = Entries()[nPosition].m_nTick;
    pEntry->m_pValues = SlotValues(Entries()[nPosition].m_nSlot);
}

// NoteChanged of the public SDK: true if the value is not the one of the newest entries.
template <typename T, bool A, bool P, typename L>
bool CInterpolatedVarArrayBase<T, A, P, L>::InternalReset(int nMode, T* pValue, int nTick) {
    CHistoryRingBuffer<T>* pHistory = GetHistory(nMode);
    if (!pHistory)
        return false;

    bool bChanged = true;
    if (pHistory->Count()) {
        bChanged = false;
        int nEntries = pHistory->Count() < 2 || this->v09(1) ? 1 : 2;
        if (m_nType & 0x40) {
            for (int i = 0; i < nEntries; ++i) {
                InterpSampleEntry_t entry;
                pHistory->GetEntry(i, &entry);
                if (memcmp(pValue, entry.m_pValues, GetMaxCount() * sizeof(T)) != 0) {
                    bChanged = true;
                    break;
                }
            }
        } else {
            for (int i = 0; i < nEntries; ++i) {
                InterpSampleEntry_t entry;
                pHistory->GetEntry(i, &entry);
                for (int j = 0; j < GetMaxCount(); ++j) {
                    if (!(pValue[j] == static_cast<const T*>(entry.m_pValues)[j])) {
                        bChanged = true;
                        break;
                    }
                }
                if (bChanged)
                    break;
            }
        }
    }
    int nStoredTicks = static_cast<int>(0.5f + (pHistory->m_flInterpolationAmount + EXTRA_INTERPOLATION_HISTORY_STORED) / g_flTickInterval);
    RemoveEntriesPreviousTo(nMode, nTick - nStoredTicks - 1);
    AddToHead(nMode, nTick, pValue, true);
    if (bChanged)
        pHistory->m_nLastChangedTick = nTick;
    return bChanged;
}

template <typename T, bool A, bool P, typename L>
void CInterpolatedVarArrayBase<T, A, P, L>::RestoreToLastNetworked(int nMode) {
    CHistoryRingBuffer<T>* pHistory = GetHistory(nMode);
    if (!pHistory || pHistory->Count() == 0)
        return;

    const T* pValues = pHistory->Values(0);
    int nCount = m_nMaxCountBits & 0x3F;
    if (m_nType & 0x40) {
        memcpy(m_pValue, pValues, nCount * sizeof(T));
    } else {
        for (int i = 0; i < nCount; ++i)
            m_pValue[i] = pValues[i];
    }
}
