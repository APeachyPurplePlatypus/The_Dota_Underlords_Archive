// src: str ("motdfile", "hostfile" change callback at server.dll:0x06f460, 0x06f4b0);
//      imp (tier0.dll!V_IsAbsolutePath);
//      guess - OnFileConVarChanged reverts motdfile/hostfile ConVars if empty, absolute, or containing ".."

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "../../include/source2/server_toolgamesimapi.h"

class Color;
class CSplitScreenSlot;

class IConVar {
public:
    virtual void SetValue(const char* pValue) = 0;
    virtual void SetValue(float flValue) = 0;
    virtual void SetValue(int nValue) = 0;
    virtual void SetValue(Color value) = 0;
    virtual const char* GetName() const = 0;
    virtual const char* GetBaseName() const = 0;
    virtual bool IsFlagSet(int64_t nFlag) const = 0;
    virtual CSplitScreenSlot GetSplitScreenPlayerSlot() const = 0;
    virtual void AddFlags(int64_t flags) = 0;
};

class ConVar {
public:
    virtual ~ConVar();

    void* m_pNext;
    bool m_bRegistered;
    const char* m_pszName;
    const char* m_pszHelpString;
    int64_t m_nFlags;
    void* m_pIConVarVtable;
    ConVar* m_pParent;
    const char* m_pszDefaultValue;
    struct CVValue_t {
        char* m_pszString;
        int m_StringLength;
        float m_fValue;
        int m_nValue;
    } m_Value;
};
static_assert(offsetof(ConVar, m_pszDefaultValue) == 0x40, "m_pszDefaultValue offset");
static_assert(offsetof(ConVar, m_Value) == 0x48, "m_Value offset");

class ConVarRef {
public:
    explicit ConVarRef(IConVar* pConVar);
    ~ConVarRef();

    const char* GetString() const { return m_pConVarState->m_Value.m_pszString; }
    const char* GetDefault() const { return m_pConVarState->m_pszDefaultValue; }
    void SetValue(const char* pValue) { m_pConVar->SetValue(pValue); }

    IConVar* m_pConVar;
    ConVar* m_pConVarState;
};
static_assert(sizeof(ConVarRef) == 0x10, "ConVarRef size");

void OnFileConVarChanged(IConVar* pVar, const char* pOldValue, float flOldValue) {
    ConVarRef ref(pVar);
    const char* pszVal = ref.GetString();
    if (!pszVal || static_cast<int>(strlen(pszVal)) <= 0 || V_IsAbsolutePath(pszVal) ||
        strstr(pszVal, "..") != nullptr) {
        ref.SetValue(ref.GetDefault());
    }
}
