#pragma once
// src: disasm server.dll:0x6d9640/client.dll:0x5bbd50 (231 B x2, ch=3, 6 rows) and
//      server.dll:0x6d9730/client.dll:0x5bbe40 (199 B x2, ch=5, 10 rows);
//      reuses frozen source2/sos_edit_item.h (SosEditItemInfo_t), tier1/utlvector.h,
//      and merged utlbuffer_char_ops_g17.h (CUtlMemoryOwned) read-only.
// Canonical Source 2 SosEditItemInfo_t CUtlVector destructor & SetCount header.

#include "source2/sos_edit_item.h"
#include "source2/utlbuffer_char_ops_g17.h"

class CSosEditItemVector
    : public CUtlVector<SosEditItemInfo_t, CUtlMemoryOwned<SosEditItemInfo_t, int> > {
public:
    void InsertMultipleBeforeImpl(int nElem, int nNum);

    ~CSosEditItemVector();
    void SetCount(int nCount);
};
