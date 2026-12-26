#pragma once
// Source 2 console registration objects: ConCommandBase, ConCommand, ConVar.
// src: RTTI ConVar (client.dll vtables 0xcef900 / 0xcef9b8), RTTI ConCommand (client.dll 0xcef878, server.dll 0xc7b600)
// Only the members whose offsets are visible in the shipped constructors/destructors are named; the rest stay typed unkNN.
#include "legacy/concommand.h"

class IConVarData {
public:
    virtual ~IConVarData();
    virtual void Unk_01();
};

typedef void (*FnChangeCallback_t)(void* var, const char* pOldValue, float flOldValue);

class ConVar : public ConCommandBase, public IConVarData {
public:
    ConVar(const char* pszName, const char* pszDefaultValue, uint64_t nFlags);
    ConVar(const char* pszName, const char* pszDefaultValue, uint64_t nFlags, const char* pszHelpString);
    ConVar(const char* pszName, const char* pszDefaultValue, uint64_t nFlags, const char* pszHelpString, FnChangeCallback_t callback);
    ConVar(const char* pszName, const char* pszDefaultValue, uint64_t nFlags, const char* pszHelpString,
           bool bHasMin, float flMin, bool bHasMax, float flMax);
    ConVar(const char* pszName, const char* pszDefaultValue, uint64_t nFlags, const char* pszHelpString,
           bool bHasMin, float flMin, bool bHasMax, float flMax, FnChangeCallback_t callback);
    virtual ~ConVar();

    void Create(const char* pszName, const char* pszDefaultValue, uint64_t nFlags, const char* pszHelpString,
                bool bHasMin, float flMin, bool bHasMax, float flMax, FnChangeCallback_t callback);
    void Init(const char* pszName, const char* pszDefaultValue, int nFlags, const char* pszHelpString,
              bool bHasMin, float flMin, bool bHasMax, float flMax, void* pChangeCallback);

    ConVar* m_pSelf;      // 0x38 (set by Create)
    const char* m_pszValue; // 0x40
    uint8_t m_unk48[0x28];  // 0x48
    int m_unk70;
    void* m_unk78;
    void* m_unk80;
};
static_assert(sizeof(ConVar) == 0x88, "ConVar size");
