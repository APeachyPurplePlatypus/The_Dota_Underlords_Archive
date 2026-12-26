#pragma once
// src: RTTI .?AVConCommandBase@@, .?AVConVar@@, .?AVIConVar@@ (client.dll ConVar vtables 0xcef900 / 0xcef9b8)
// Minimal tier1 ConVar declaration for game code that sets a file-scope ConVar directly.
// Layout follows the tier1 convar.cpp reconstruction (work/src/tus/tier1_convar.cpp); only what callers need.
//
// IConVar secondary vtable (ConVar+0x30, client.dll 0xcef9b8) starts with the four SetValue overloads
// in MSVC overload order: Color 0xbfada0, int 0xbfad70, float 0xbfad80, const char* 0xbfad90; each
// forwards to m_pParent's InternalSet*Value (primary slots 19/18/17/16).
// A call on a named ConVar object is direct: `lea rcx,[cvar+0x30]; call ConVar::SetValue(int)`.
#include <stddef.h>
#include <stdint.h>

class Color;

#define FCVAR_NEVER_AS_STRING (1 << 12)

class ConCommandBase {
public:
    virtual ~ConCommandBase();
    virtual bool IsCommand() const;
    virtual bool IsFlagSet(uint64_t flag) const;
    virtual void AddFlags(uint64_t flags);
    virtual void RemoveFlags(uint64_t flags);
    virtual uint64_t GetFlags() const;
    virtual const char* GetName() const;
    virtual const char* GetHelpText() const;
    virtual bool IsRegistered() const;
    virtual int GetDLLIdentifier() const;
    virtual void CreateBase(const char* pName, const char* pHelpString = 0, uint64_t flags = 0);
    virtual void Init();
    virtual void Register();

    ConCommandBase* m_pNext;     // +0x08
    bool m_bRegistered;          // +0x10
    const char* m_pszName;       // +0x18
    const char* m_pszHelpString; // +0x20
    uint64_t m_nFlags;           // +0x28
};
static_assert(sizeof(ConCommandBase) == 0x30, "ConCommandBase size");

class IConVar {
public:
    virtual void SetValue(const char* pValue) = 0;
    virtual void SetValue(float flValue) = 0;
    virtual void SetValue(int nValue) = 0;
    virtual void SetValue(Color value) = 0;
};

class ConVar : public ConCommandBase, public IConVar {
public:
    virtual void SetValue(const char* pValue) override; // src: client.dll:0xbfad90
    virtual void SetValue(float flValue) override;      // src: client.dll:0xbfad80
    virtual void SetValue(int nValue) override;         // src: client.dll:0xbfad70
    virtual void SetValue(Color value) override;        // src: client.dll:0xbfada0

    // tier1 inline accessor (shipped inline at every caller; str "FCVAR_NEVER_AS_STRING")
    const char* GetString() const {
        if (m_nFlags & FCVAR_NEVER_AS_STRING)
            return "FCVAR_NEVER_AS_STRING";
        const char* str = m_pParent->m_pszString;
        return str ? str : "";
    }

    ConVar* m_pParent;             // +0x38
    const char* m_pszDefaultValue; // +0x40
    char* m_pszString;             // +0x48
    int m_StringLength;            // +0x50
    float m_fValue;                // +0x54
    int m_nValue;                  // +0x58
};
static_assert(offsetof(ConVar, m_pParent) == 0x38, "ConVar::m_pParent offset");
static_assert(offsetof(ConVar, m_nValue) == 0x58, "ConVar::m_nValue offset");
