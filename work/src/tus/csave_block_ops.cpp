// src: RTTI (.?AVCSave@@ in server.dll & client.dll; vtable server.dll:0xef3760);
//      disasm server.dll:0x738010 / client.dll:0x6f7e60 (WriteUtlStringData, 3ch 191 B x2, exact-refs),
//             server.dll:0x73bab0 / client.dll:0x6fb100 (StartBlock, 5ch 244 B x2),
//             server.dll:0x738650 / client.dll:0x6f84a0 (WriteUtlString, 1ch 146 B x2),
//             server.dll:0x7385b0 / client.dll:0x6f8400 (WriteUtlSymbolLarge, 1ch 146 B x2);
//      reads frozen source2/csave_writer.h & source2/tier1/utlvector.h read-only.
// Reconstructed Source 2 CSave block & string save methods (server & client).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`)

#include <string.h>

#include "source2/csave_block_ops.h"

// server.dll:0x73bab0 / client.dll:0x6fb100 (5ch, 244 B x2)
void CSave::StartBlock(const char* pszName) {
    WriteHeader(pszName, 0);
    int32_t nPos = GetWritePos();
    m_BlockStartStack.AddToTail(nPos);
}

// server.dll:0x738650 / client.dll:0x6f84a0 (1ch, 146 B x2)
void CSave::WriteUtlString(const char* pname, const CUtlStringSave* pValue, int32_t count) {
    int32_t totalLen = 0;
    for (int32_t i = 0; i < count; ++i) {
        totalLen += static_cast<int32_t>(strlen(pValue[i].Get())) + 1;
    }
    WriteHeader(pname, totalLen);
    WriteUtlStringData(pValue, count);
}

// server.dll:0x7385b0 / client.dll:0x6f8400 (1ch, 146 B x2)
void CSave::WriteUtlSymbolLarge(const char* pname, const CUtlStringSave* pValue, int32_t count) {
    int32_t totalLen = 0;
    for (int32_t i = 0; i < count; ++i) {
        totalLen += static_cast<int32_t>(strlen(pValue[i].Get())) + 1;
    }
    WriteHeader(pname, totalLen);
    WriteUtlSymbolLargeData(pValue, count);
}

// server.dll:0x738010 / client.dll:0x6f7e60 (3ch, 191 B x2, exact-refs)
void CSave::WriteUtlStringData(const CUtlStringSave* pValue, int32_t count) {
    for (int32_t i = 0; i < count; ++i) {
        const char* pStr = pValue[i].Get();
        WriteData(pStr, static_cast<int32_t>(strlen(pStr)) + 1);
    }
}
