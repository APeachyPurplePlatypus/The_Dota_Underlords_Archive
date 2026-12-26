// src: str "thisEntity", "InputRunPrivateScript", "Entity \"%s\" encountered an error in RunPrivateScript()\n"
//      RTTI .?AVCEntityInstance@@ (server.dll:0xb19380, client.dll:0xa68480, 390 B, 2-DLL twin)
#include <stdint.h>

enum LoggingSeverity_t {
    LS_MESSAGE = 0,
    LS_WARNING = 2,
};

extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);
extern "C" __declspec(dllimport) void LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);

class IMemAlloc {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

enum ScriptFieldType_t : int16_t {
    FIELD_STRING = 2,
    FIELD_CSTRING = 30,
    FIELD_HSCRIPT = 31,
};

enum ScriptVariantFlags_t : int16_t {
    SV_FREE = 1,
};

struct ScriptVariant_t {
    void* m_pValue;
    int16_t m_type;
    int16_t m_flags;

    explicit ScriptVariant_t(void* hScript) {
        m_type = FIELD_HSCRIPT;
        m_flags = 0;
        m_pValue = hScript;
    }

    ~ScriptVariant_t() {
        if (m_flags & SV_FREE) {
            g_pMemAlloc->Free(m_pValue);
        }
    }
};

struct variant_t {
    union {
        const char* m_pszValue;
        void* m_pValue;
    };
    int16_t m_type;
    int16_t m_flags;

    const char* String() const;
};

extern bool VariantToString(const variant_t* pVariant, char* pszBuf, int nBufSize); // src: server.dll:0x0a35d0

const char* variant_t::String() const {
    if (m_type == FIELD_CSTRING) {
        return m_pszValue;
    }
    if (m_type == FIELD_STRING) {
        return m_pszValue ? m_pszValue : "";
    }
    static char s_szBuf[512];
    VariantToString(this, s_szBuf, sizeof(s_szBuf));
    return s_szBuf;
}

struct inputdata_t {
    void* m_pActivator;
    void* m_pCaller;
    int m_nOutputID;
    int m_nPad;
    const variant_t* m_pValue;
};

enum ScriptStatus_t {
    SCRIPT_ERROR = -1,
};

class IScriptVM {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual ScriptStatus_t Run(void* hScript, void* hScope, bool bWait) = 0; // +0x58
    virtual void Slot12() = 0;
    virtual void* CompileScript(const char* pszScript, const char* pszId) = 0; // +0x68
    virtual void ReleaseScript(void* hScript) = 0; // +0x70
    virtual void* CreateScope(const char* pszScope, void* hParent) = 0; // +0x78
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual bool SetValue(void* hScope, const char* pszKey, const ScriptVariant_t& value) = 0; // +0xf0
};

extern IScriptVM* g_pScriptVM; // src: server.dll:0x125e668
extern int g_nLogVScript;      // src: server.dll:0x125bac4

class CEntityIdentity {
public:
    void* m_pReserved[5];
    void* m_hScriptInstance; // +0x28

    const char* GetDebugName() const; // src: server.dll:0xb155d0
};

class CEntitySystem {
public:
    void* RegisterScriptInstance(class CEntityInstance* pEnt, const char* pszName); // src: server.dll:0xb3c4b0
};

extern CEntitySystem g_EntitySystem; // src: server.dll:0x1253aa0

class CEntityInstance {
public:
    virtual ~CEntityInstance() {}
    void InputRunPrivateScript(inputdata_t& inputdata);

    void* m_pReserved8;         // +0x08
    CEntityIdentity* m_pEntity; // +0x10
    void* m_hPrivateScriptScope; // +0x18
};

void CEntityInstance::InputRunPrivateScript(inputdata_t& inputdata) {
    const char* pszScript = inputdata.m_pValue->String();
    if (!m_hPrivateScriptScope) {
        m_hPrivateScriptScope = g_pScriptVM->CreateScope(nullptr, nullptr);
        if (m_hPrivateScriptScope) {
            if (!m_pEntity->m_hScriptInstance) {
                m_pEntity->m_hScriptInstance = g_EntitySystem.RegisterScriptInstance(this, nullptr);
            }
            ScriptVariant_t entVar(m_pEntity->m_hScriptInstance);
            g_pScriptVM->SetValue(m_hPrivateScriptScope, "thisEntity", entVar);
        }
    }

    void* hScript = g_pScriptVM->CompileScript(pszScript, "InputRunPrivateScript");
    if (hScript) {
        ScriptStatus_t status = g_pScriptVM->Run(hScript, m_hPrivateScriptScope, true);
        g_pScriptVM->ReleaseScript(hScript);
        if (status == SCRIPT_ERROR && LoggingSystem_IsChannelEnabled(g_nLogVScript, LS_WARNING)) {
            LoggingSystem_Log(
                g_nLogVScript,
                LS_WARNING,
                "Entity \"%s\" encountered an error in RunPrivateScript()\n",
                m_pEntity->GetDebugName());
        }
    }
}
