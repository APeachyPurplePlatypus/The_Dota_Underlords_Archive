// src: RTTI (.?AVCSaveRestoreShared@@ in server.dll & client.dll);
//      disasm server.dll:0x7395d0 / client.dll:0x6f9420 (225 B, 5 ch x2).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/saverestore_shared_g12.h"

CSaveRestoreShared::~CSaveRestoreShared() { // src: server.dll:0x7395d0, client.dll:0x6f9420 (??_G, 225 B, 5 ch x2)
    ResetSharedState(0, "");
    if (m_pData) {
        delete m_pData;
    }
}
