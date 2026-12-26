#pragma once
// src: RTTI (.?AVCDefaultResponseSystemSaveRestoreBlockHandler@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x6eb2d0 (57 B).
// Standalone Source 2 server CDefaultResponseSystemSaveRestoreBlockHandler header.

#include <stddef.h>
#include <stdint.h>

class IResponseSaveRestoreReader {
public:
    virtual void Rs00(); virtual void Rs01(); virtual void Rs02(); virtual void Rs03();
    virtual void Rs04(); virtual void Rs05(); virtual void Rs06(); virtual void Rs07();
    virtual void Rs08(); virtual void Rs09(); virtual void Rs10(); virtual void Rs11();
    virtual void Rs12(); virtual void Rs13();
    virtual void ReadShort(int16_t* pValue, int32_t nCount, void* pField); // slot 14 (+0x70)
};

extern int16_t g_nResponseSystemSaveVersion; // src: server.dll:0x117c480

// ---- CDefaultResponseSystemSaveRestoreBlockHandler (server.dll:0x6eb2d0) ----
class CDefaultResponseSystemSaveRestoreBlockHandler {
public:
    virtual ~CDefaultResponseSystemSaveRestoreBlockHandler();
    void ReadSaveHeader(IResponseSaveRestoreReader* pRestore); // server.dll:0x6eb2d0 (57 B)

    bool m_bVersionMatches; // +0x08
};
static_assert(offsetof(CDefaultResponseSystemSaveRestoreBlockHandler, m_bVersionMatches) == 0x08, "CDefaultResponseSystemSaveRestoreBlockHandler::m_bVersionMatches");
