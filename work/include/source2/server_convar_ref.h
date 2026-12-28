#pragma once
// src: public Source SDK tier1/convar.h ConVarRef, for sources that use the ConVar class of server_entities.h
// (tier1/convar.h has its own ConVar class and cannot be included with it).
#include "server_entities.h"

class IConVar;

class ConVarRef {
public:
    explicit ConVarRef(const char* pName); // src: server.dll:0xbdb030
    explicit ConVarRef(IConVar* pConVar);  // src: server.dll:0xbdaf90
    ConVarRef(const char* pName, bool bIgnoreMissing); // src: server.dll:0xbdb050; public Source SDK convar.h
    ~ConVarRef();                          // src: server.dll:0xbdb1b0
    bool IsValid() const;                  // src: server.dll:0xbdc330
    bool GetBool() const { return GetInt() != 0; }
    int GetInt() const { return m_pConVarState->m_nValue; }

    void* m_pConVar;        // +0x00 IConVar*
    ConVar* m_pConVarState; // +0x08
};
static_assert(sizeof(ConVarRef) == 0x10, "ConVarRef size");
