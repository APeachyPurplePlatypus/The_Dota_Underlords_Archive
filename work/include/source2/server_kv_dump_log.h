#pragma once
// src: RTTI (.?AVCKeyValuesDumpContextToLoggingChannel@@ in server.dll, COL off=0x0);
//      str (" {\n", "<< NULL >>\n", "}\n");
//      imp (tier0.dll!KeyValuesSystem, tier0.dll!LoggingSystem_LogDirect);
//      disasm (server.dll:0xbe1f40, 0xbe1fd0, 0xbe20a0).
// Standalone Source 2 server CKeyValuesDumpContextToLoggingChannel header.

#include <stddef.h>
#include <stdint.h>

class IKVLogSystem {
public:
    virtual void Ks0(); virtual void Ks1(); virtual void Ks2();
    virtual const char* GetStringForSymbol(int32_t hSymbol); // slot 3 (+0x18)
};

extern "C" {
__declspec(dllimport) IKVLogSystem* KeyValuesSystem();
__declspec(dllimport) void LoggingSystem_LogDirect(int32_t nChannelID, int32_t eSeverity, const char* pszMessage);
}

struct CKVLogDumpNode {
    uint64_t m_Opaque00;   // +0x00 // RULE-EXCEPTION: filler-member, opaque KeyValues prefix before m_iKeyName (+0x08)
    uint32_t m_iKeyName;   // +0x08 (low 24 bits hold HKeySymbol)
};
static_assert(offsetof(CKVLogDumpNode, m_iKeyName) == 0x08, "CKVLogDumpNode::m_iKeyName");

// ---- CKeyValuesDumpContextToLoggingChannel (server.dll engine KeyValues dumper) ----
class CKeyValuesDumpContextToLoggingChannel {
public:
    virtual void Kv0();
    virtual bool KvBeginKey(CKVLogDumpNode* pKey, int32_t nIndentLevel); // slot 1 (+0x08) server.dll:0xbe1f40 (138 B)
    virtual bool KvEndKey(CKVLogDumpNode* pKey, int32_t nIndentLevel);   // slot 2 (+0x10) server.dll:0xbe1fd0 (63 B)
    virtual bool KvWriteIndent(int32_t nIndentLevel);                    // slot 3 (+0x18)
    virtual bool KvWriteText(const char* pszText);                       // slot 4 (+0x20) server.dll:0xbe20a0 (26 B)

    int32_t m_ChannelID; // +0x08
    int32_t m_Severity;  // +0x0c
};
static_assert(offsetof(CKeyValuesDumpContextToLoggingChannel, m_ChannelID) == 0x08, "m_ChannelID");
static_assert(offsetof(CKeyValuesDumpContextToLoggingChannel, m_Severity) == 0x0c, "m_Severity");
static_assert(sizeof(CKeyValuesDumpContextToLoggingChannel) == 0x10, "CKeyValuesDumpContextToLoggingChannel size");
