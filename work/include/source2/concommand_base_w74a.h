#pragma once
// Source 2 console registration objects: ConCommandBase, ConCommand, ConVar.
// src: RTTI ConVar (client.dll vtables 0xcef900 / 0xcef9b8), RTTI ConCommand (client.dll 0xcef878, server.dll 0xc7b600)
// Only the members whose offsets are visible in the shipped constructors are named; the rest stay typed unkNN.
#include <stdint.h>
#include <stddef.h>

class ConCommandBase {
public:
    virtual ~ConCommandBase();
    virtual void Unk_01();

    ConCommandBase* m_pNext;     // 0x08 singly linked list of registered commands
    bool m_bRegistered;          // 0x10
    bool m_bUnk11;               // 0x11
    const char* m_pszName;       // 0x18
    const char* m_pszHelpString; // 0x20
    uint64_t m_nFlags;           // 0x28

    ConCommandBase() : m_pNext(nullptr), m_bRegistered(false), m_bUnk11(false), m_pszName(nullptr), m_pszHelpString(nullptr), m_nFlags(0) {}
};
static_assert(sizeof(ConCommandBase) == 0x30, "ConCommandBase size");

class IConVarData {
public:
    virtual ~IConVarData();
    virtual void Unk_01();
};

class ConVar : public ConCommandBase, public IConVarData {
public:
    ConVar(const char* pszName, const char* pszDefaultValue, int nFlags);
    void Init(const char* pszName, const char* pszDefaultValue, int nFlags, const char* pszHelpString,
              bool bHasMin, float flMin, bool bHasMax, float flMax, void* pChangeCallback);

    ConVar* m_pSelf;      // 0x38 (set by Init)
    const char* m_pszValue; // 0x40
    uint8_t m_unk48[0x28];  // 0x48
    struct CCallbackList { int m_nCount; void* m_pData; void* m_pExtra; CCallbackList() : m_nCount(0), m_pData(nullptr), m_pExtra(nullptr) {} } m_callbacks;
};
