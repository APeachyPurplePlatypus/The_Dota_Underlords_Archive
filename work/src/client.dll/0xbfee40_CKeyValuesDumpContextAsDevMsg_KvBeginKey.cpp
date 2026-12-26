// src: RTTI (.?AVCKeyValuesDumpContextAsDevMsg@@ in client.dll); str "developer" @ 0xe49450
// client.dll:0xbfee40 CKeyValuesDumpContextAsDevMsg::KvBeginKey (300 B)
// Mirrors server.dll:0xbe1f40 KvBeginKey, plus a "developer" ConVarRef level gate.
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier1/keyvalues.h"

struct CDevConVar {
    void* m_pVTable;              // +0x00
    void* m_pNext;                // +0x08
    bool m_bRegistered;           // +0x10
    bool m_bFlag11;               // +0x11 // src: FUN_bfacb0 tests this byte
    const char* m_pszName;        // +0x18
    const char* m_pszHelpString;  // +0x20
    uint64_t m_nFlags;            // +0x28
    void* m_pParent;              // +0x30
    const char* m_pszDefaultValue;// +0x38
    char* m_pszStringValue;       // +0x40
    int32_t m_nStringLength;      // +0x48
    float m_flFloatValue;         // +0x4c
    int64_t m_nValue50;           // +0x50
    int32_t m_nIntValue;          // +0x58
};
static_assert(offsetof(CDevConVar, m_nIntValue) == 0x58, "");

struct CDevConVarRef {
    explicit CDevConVarRef(const char* pszName); // src: client.dll:0xbf9740
    ~CDevConVarRef();                            // src: client.dll:0xbf98e0
    bool IsValid() const;                        // src: FUN_bfacb0
    void* m_pHandle;
    CDevConVar* m_pConVar;
};

class CKeyValuesDumpContextAsDevMsg {
public:
    virtual bool KvBeginKey(CKeyValuesTier1* pKey, int nIndentLevel);
    virtual bool KvWriteValue(CKeyValuesTier1* pVal, int nIndentLevel);
    virtual bool KvEndKey(CKeyValuesTier1* pKey, int nIndentLevel);
    virtual bool KvWriteIndent(int nIndentLevel);
    virtual bool KvWriteText(const char* pszText);
    int m_nDevLevel;
};

bool CKeyValuesDumpContextAsDevMsg::KvBeginKey(CKeyValuesTier1* pKey, int nIndentLevel) {
    static CDevConVarRef s_developer("developer");
    if (s_developer.IsValid() && s_developer.m_pConVar->m_nIntValue < m_nDevLevel) {
        return false;
    }
    const char* pszSuffix;
    if (pKey) {
        if (!KvWriteIndent(nIndentLevel)) {
            return false;
        }
        const char* pszName = KeyValuesSystem()->GetStringForSymbol(pKey->m_iKeyName);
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
