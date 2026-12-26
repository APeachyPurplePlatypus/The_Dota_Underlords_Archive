// src: RTTI (CEventsSaveDataOps::IsEmpty 2-DLL open pair = 272 B, exact-refs:
//            server.dll:0xb34a80 & client.dll:0xa6b370, entity2 >= 0xb0fe80, zero /d2).
// Canonical recipe: area=engine (14.29.30037, --profile valve, /Iwork/include).

#include "source2/events_save_data_ops.h"

bool CEventsSaveDataOps::IsEmpty(const EventsSaveFieldInfo_t& fieldInfo) {
    CBaseEntityOutput* pOut = reinterpret_cast<CBaseEntityOutput*>(fieldInfo.m_pField);
    int nCount = fieldInfo.m_pTypeDesc->m_nFieldSize;
    for (int i = 0; i < nCount; ++i) {
        if (pOut->NumberOfElements() != 0 || pOut->HasExtraState()) {
            return false;
        }
        pOut = reinterpret_cast<CBaseEntityOutput*>(reinterpret_cast<char*>(pOut) + fieldInfo.m_pTypeDesc->m_nFieldStride);
    }
    return true;
}
