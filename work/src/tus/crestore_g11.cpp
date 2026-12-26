// src: RTTI (.?AVCRestore@@ in server.dll & client.dll);
//      disasm server.dll:0x73d0b0 / client.dll:0x6fc700 (StartBlock, 244 B / 3ch x 2 = 6 open rows).
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/crestore_g11.h"

void CRestore::StartBlock(CRestoreBlockHeader* pHeader) {
    ReadHeader(pHeader);
    int32_t nPos = GetPosition();
    m_BlockStack.AddToTail(nPos + static_cast<int32_t>(pHeader->m_nSize));
}

// server.dll:0x73d240, client.dll:0x6fc890
void CRestore::SkipFields() {
    int32_t nFields = ReadInt();
    for (int32_t i = 0; i < nFields; i++) {
        CRestoreBlockHeader header;
        ReadHeader(&header);
        static_cast<CSaveRestoreSegment*>(m_pSaveData)->MoveCurPos(header.m_nSize);
    }
}
