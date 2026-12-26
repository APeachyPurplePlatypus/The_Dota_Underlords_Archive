// src: RTTI CSaveRestoreBlockSet slots 2, 3, 6 and 7; str "%-16.16s | ", "Block Headers | ", "Entities"
//      (server.dll:0x735150 / client.dll:0x6f5f00, 1201 B; server.dll:0x735700 / client.dll:0x6f64b0, 882 B;
//      server.dll:0x734fa0 / client.dll:0x6f5d50, 424 B; server.dll:0x735b50 / client.dll:0x6f6900, 418 B);
//      public SDK game/shared/saverestore.cpp CSaveRestoreBlockSet
#include "include/saverestore_blockset_ops.h"
#include "../client.dll/include/w171_saverestore_utlvector.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen);

// src: public SDK public/isaverestore.h
struct SaveRestoreFieldInfo_t {
    void* pField;
    void* pOwner;
    typedescription_t* pTypeDesc;
};

constexpr int FIELD_EMBEDDED = 10; // the last template argument in the RTTI name of the ops

// src: public SDK public/saverestore_utlvector.h SaveUtlVector / RestoreUtlVector
template <int FIELD_TYPE, class UTLVECTOR>
static inline void SaveUtlVector(IESRSave* pSave, UTLVECTOR* pVector) {
    ISaveRestoreOps* pOps = CUtlVectorDataopsInstantiator<FIELD_TYPE>::GetDataOps(pVector);
    SaveRestoreFieldInfo_t fieldInfo = {pVector, nullptr, nullptr};
    pOps->Save(fieldInfo, reinterpret_cast<ISave*>(pSave));
}

template <int FIELD_TYPE, class UTLVECTOR>
static inline void RestoreUtlVector(IESRRestore* pRestore, UTLVECTOR* pVector) {
    ISaveRestoreOps* pOps = CUtlVectorDataopsInstantiator<FIELD_TYPE>::GetDataOps(pVector);
    SaveRestoreFieldInfo_t fieldInfo = {pVector, nullptr, nullptr};
    pOps->Restore(fieldInfo, reinterpret_cast<IRestore*>(pRestore));
}

void CSaveRestoreBlockSet::PostSave(IESRSave* pSave) {
    pSave->SetAsyncInfo(false, "");
    int32_t nBase = pSave->GetWritePos();
    // room for the headers, filled in below once the places are known
    int32_t nUnknown = -1;
    CUtlVector<SaveRestoreBlockHeader_t> placeholders;
    placeholders.SetCountNonDestructively(m_BlockHeaders.Count());
    memset(placeholders.Base(), 0xff, placeholders.Count() * sizeof(SaveRestoreBlockHeader_t));
    for (int i = 0; i < m_Handlers.Count(); i++) {
        _V_strncpy(placeholders[i].m_sBlockName, m_Handlers[i]->GetBlockName(), sizeof(placeholders[i].m_sBlockName));
    }
    pSave->WriteInt(&nUnknown, 1);
    pSave->WriteInt(&nUnknown, 1);
    pSave->SetPlaceholderMode(true);
    SaveUtlVector<FIELD_EMBEDDED>(pSave, &placeholders);
    pSave->SetPlaceholderMode(false);
    for (int i = 0; i < m_Handlers.Count(); i++) {
        ISaveRestoreBlockHandler* pHandler = m_Handlers[i];
        m_BlockHeaders[i].m_locHeader = pSave->GetWritePos() - nBase;
        CESRSaveScope handlerScope(pSave, CESRFmtStr("%-16.16s | ", pHandler->GetBlockName()).Access());
        pHandler->PostSave(pSave);
    }
    m_nLocHeader = pSave->GetWritePos() - nBase;
    CESRSaveScope scope(pSave, "Block Headers | ");
    int32_t nEnd = pSave->GetWritePos();
    pSave->SetWritePos(nBase);
    pSave->WriteInt(&m_nLocHeader, 1);
    pSave->WriteInt(&m_nLocBody, 1);
    SaveUtlVector<FIELD_EMBEDDED>(pSave, &m_BlockHeaders);
    pSave->SetWritePos(nEnd);
}

void CSaveRestoreBlockSet::ReadRestoreHeaders(IESRRestore* pRestore) {
    CESRRestoreScope scope(pRestore, "Block Headers | ");
    int32_t nBase = pRestore->GetReadPos();
    pRestore->ReadInt(&m_nLocHeader, 1, 0);
    pRestore->ReadInt(&m_nLocBody, 1, 0);
    RestoreUtlVector<FIELD_EMBEDDED>(pRestore, &m_BlockHeaders);
    for (int i = 0; i < m_Handlers.Count(); i++) {
        ISaveRestoreBlockHandler* pHandler = m_Handlers[i];
        int32_t nLocation = GetBlockHeaderLoc(pHandler->GetBlockName());
        if (nLocation != -1) {
            CESRRestoreScope handlerScope(pRestore, CESRFmtStr("%-16.16s | ", pHandler->GetBlockName()).Access());
            pRestore->SetReadPos(nBase + nLocation);
            pHandler->ReadRestoreHeaders(pRestore);
        }
    }
    pRestore->SetReadPos(nBase + m_nLocHeader);
}

void CSaveRestoreBlockSet::Save(IESRSave* pSave) {
    int32_t nBase = pSave->GetWritePos();
    for (int i = 0; i < m_Handlers.Count(); i++) {
        ISaveRestoreBlockHandler* pHandler = m_Handlers[i];
        m_BlockHeaders[i].m_locBody = pSave->GetWritePos() - nBase;
        bool bReport = V_stricmp_fast(pHandler->GetBlockName(), "Entities") != 0;
        CESRSaveScope scope(pSave, CESRFmtStr("%-16.16s | ", pHandler->GetBlockName()).Access(), bReport);
        pHandler->Save(pSave);
    }
    m_nLocBody = pSave->GetWritePos() - nBase;
}

void CSaveRestoreBlockSet::Restore(IESRRestore* pRestore, int32_t nLevel, bool bCreatePlayers) {
    int32_t nBase = pRestore->GetReadPos();
    for (int i = 0; i < m_Handlers.Count(); i++) {
        ISaveRestoreBlockHandler* pHandler = m_Handlers[i];
        bool bReport = V_stricmp_fast(pHandler->GetBlockName(), "Entities") != 0;
        CESRRestoreScope scope(pRestore, CESRFmtStr("%-16.16s | ", pHandler->GetBlockName()).Access(), bReport);
        CallBlockHandlerRestore(pHandler, nBase, pRestore, nLevel, bCreatePlayers);
    }
    pRestore->SetReadPos(nBase + m_nLocBody);
}
