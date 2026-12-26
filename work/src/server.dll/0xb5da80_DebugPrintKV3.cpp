// src: server.dll:0xb5da80 (342 B, 3-chunk chain) DebugPrintKV3: str "Failed to convert KV3 to string; error: %s\n";
//      saves the KV3 value as header-less text into a TEXT_BUFFER (SaveKV3TextChecked, server.dll:0xb69ad0) and prints it
//      through Msg in 1 KB pieces, stopping at the terminating nul. kv3lib KeyValues3 core, server.dll 0xb5bc80-0xb64000.
// Canonical recipe: area=tier1 (14.29.30037, --profile valve, /fp:fast).

#include "../../include/source2/tier1/utlbuffer.h"
#include "../../include/source2/tier1/utlstring.h"
#include "../../include/source2/tier1/kv3.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg
__declspec(dllimport) void DevMsg(const char* pMsg, ...);          // src: imp:tier0.dll!?DevMsg@@YAXPEBDZZ

void DebugPrintKV3(const KeyValues3* pKV) {
    CUtlBuffer buf(0, 0, CUtlBuffer::TEXT_BUFFER);
    CUtlString error;
    if (SaveKV3TextChecked(pKV, &error, &buf)) {
        buf.SeekGet(CUtlBuffer::SEEK_HEAD, 0);
        while (buf.IsValid()) {
            int nRemaining = buf.GetBytesRemaining();
            if (nRemaining == 0) {
                break;
            }
            char szLine[1024];
            memset(szLine, 0, sizeof(szLine));
            int nLen = (unsigned)nRemaining < sizeof(szLine) - 1 ? nRemaining : sizeof(szLine) - 1;
            buf.Get(szLine, nLen);
            Msg("%s", szLine);
            for (int i = 0; i < nLen; ++i) {
                if (szLine[i] == '\0') {
                    return;
                }
            }
        }
    } else {
        DevMsg("Failed to convert KV3 to string; error: %s\n", error.Get());
    }
}
