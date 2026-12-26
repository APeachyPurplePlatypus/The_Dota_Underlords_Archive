// src: RTTI (.?AVCKeyValuesDumpContextToLoggingChannel@@ in server.dll, COL off=0x0);
//      str (" {\n", "<< NULL >>\n", "}\n");
//      imp (tier0.dll!KeyValuesSystem, tier0.dll!LoggingSystem_LogDirect);
//      disasm (server.dll:0xbe1f40, 0xbe1fd0, 0xbe20a0 via work/include/source2/server_kv_dump_log.h).
// Reconstructed Source 2 server CKeyValuesDumpContextToLoggingChannel methods (3 RVAs / 227 B):
//   KvBeginKey (0xbe1f40, 138 B), KvEndKey (0xbe1fd0, 63 B), KvWriteText (0xbe20a0, 26 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_kv_dump_log.h"

// server.dll:0xbe1f40 (138 B)
bool CKeyValuesDumpContextToLoggingChannel::KvBeginKey(CKVLogDumpNode* pKey, int32_t nIndentLevel) {
    const char* pszSuffix;
    if (pKey) {
        if (!KvWriteIndent(nIndentLevel)) {
            return false;
        }
        const char* pszName = KeyValuesSystem()->GetStringForSymbol(static_cast<int32_t>(pKey->m_iKeyName & 0xFFFFFFu));
        if (!KvWriteText(pszName)) {
            return false;
        }
        pszSuffix = " {\n";
    } else {
        if (!KvWriteIndent(nIndentLevel)) {
            return false;
        }
        pszSuffix = "<< NULL >>\n";
    }
    if (!KvWriteText(pszSuffix)) {
        return false;
    }
    return true;
}

// server.dll:0xbe1fd0 (63 B)
bool CKeyValuesDumpContextToLoggingChannel::KvEndKey(CKVLogDumpNode* pKey, int32_t nIndentLevel) {
    if (pKey) {
        if (!KvWriteIndent(nIndentLevel)) {
            return false;
        }
        if (!KvWriteText("}\n")) {
            return false;
        }
    }
    return true;
}

// server.dll:0xbe20a0 (26 B)
bool CKeyValuesDumpContextToLoggingChannel::KvWriteText(const char* pszText) {
    LoggingSystem_LogDirect(m_ChannelID, m_Severity, pszText);
    return true;
}
