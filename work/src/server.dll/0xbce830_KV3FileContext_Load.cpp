// src: str "Failed to open file" (server.dll:0xbce830, 241 B, and its client twin); the caller server.dll:0x753760 prints
//      "Parse error on %s: %s\n" with m_strError and then destroys the KeyValues3 context and the string.
// guess: class and member names. LoadKV3 parameter order: public Source 2 SDK keyvalues3.h (context, error, input, format, name).
#include "source2/tier1/kv3_context.h"
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/utlstring.h"
#include "source2/filesystem.h"

extern IFileSystem* g_pFullFileSystem;       // server.dll:0x1254320
extern const CKV3FormatInfo g_KV3Format_Generic; // server.dll:0x11ef340 (name pointer, then the 16-byte id), guess: name

bool LoadKV3(CKeyValues3Context* pContext, CUtlString* pError, CUtlBuffer* pInput, const CKV3FormatInfo& format,
             const char* pszName); // server.dll:0xb60d40

class CKV3FileContext {
public:
    explicit CKV3FileContext(const char* pszFileName);

private:
    CUtlString m_strError;        // +0x00
    CKeyValues3Context m_Context; // +0x08
    bool m_bLoaded;               // +0x638
};

// server.dll:0xbce830 (241 B)
CKV3FileContext::CKV3FileContext(const char* pszFileName) : m_bLoaded(false) {
    CUtlBuffer buf(0, 0, CUtlBuffer::TEXT_BUFFER);
    m_bLoaded = g_pFullFileSystem->ReadFile(pszFileName, nullptr, buf);
    if (m_bLoaded) {
        if (!LoadKV3(&m_Context, &m_strError, &buf, g_KV3Format_Generic, pszFileName)) {
            m_bLoaded = false;
        }
    } else {
        m_strError.Format("Failed to open file");
    }
}
