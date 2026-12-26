#pragma once
// src: RTTI (.?AVCEnvTimeOfDayPreviewer@@ in server.dll & client.dll);
//      disasm server.dll:0x3be310 / client.dll:0x27d920 (31 B x2),
//             server.dll:0x3be350 / client.dll:0x27d960 (54 B x2),
//             server.dll:0x3be390 / client.dll:0x27d9a0 (54 B x2);
//      reads frozen source2/tod_previewer.h read-only.
// Canonical Source 2 CEnvTimeOfDayPreviewer helper ops header (0 duplicated fields).

#include <stddef.h>
#include <stdint.h>

#include "source2/tod_previewer.h"

extern void ResetTimeOfDayStaticBlock(CTimeOfDayStaticBlock* pBlock); // src: server.dll:0x3ba5b0, client.dll:0x279bc0
extern void QueryTimeOfDayDynamicEntry(void** ppOutKey, void** ppOutVal,
                                       CTimeOfDayDynamicKeys* pKeys,
                                       CTimeOfDayDynamicValues* pVals,
                                       void* pQueryArg); // src: server.dll:0x3b8e70, client.dll:0x278480

class CEnvTimeOfDayPreviewerOps : public CEnvTimeOfDayPreviewer {
public:
    void OnPreviewerResetComplete(); // src: server.dll:0x3be3d0, client.dll:0x27d9e0

    void ResetPreviewer();                 // src: server.dll:0x3be310, client.dll:0x27d920 (31 B x2)
    void* LookupDynamicKey(void* pArg);    // src: server.dll:0x3be350, client.dll:0x27d960 (54 B x2)
    void* LookupDynamicValue(void* pArg);  // src: server.dll:0x3be390, client.dll:0x27d9a0 (54 B x2)
};
