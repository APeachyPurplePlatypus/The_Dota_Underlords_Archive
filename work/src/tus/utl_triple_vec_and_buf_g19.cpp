// src: disasm server.dll:0x6d9640/client.dll:0x5bbd50 (out-of-line ~CUtlVector<SosEditItemInfo_t>) &
//      server.dll:0x6d9730/client.dll:0x5bbe40 (CUtlVector<SosEditItemInfo_t>::SetCountNonDestructively) (16 rows)
#include "source2/sos_edit_item.h"
#include "source2/tier1/utlvector.h"

template CUtlVector<SosEditItemInfo_t>::~CUtlVector();
template void CUtlVector<SosEditItemInfo_t>::SetCountNonDestructively(int);
