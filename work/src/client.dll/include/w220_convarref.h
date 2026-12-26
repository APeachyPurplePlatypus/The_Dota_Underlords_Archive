#pragma once
// src: tier1 convar.cpp ConVarRef (client.dll 0xbf9740 ConVarRef(const char*) -> Init(pName, false) at 0xbfa2f0;
//      0xbf98e0 removes the reference from the console placeholder list on destruction)
// Local ConVarRef used by game code to poke another module's ConVar by name. SetValue(const char*) /
// SetValue(float) dispatch through IConVar slots 3 (+0x18) / 2 (+0x10); GetFloat reads the state's m_fValue.
#include "w220_convar.h"

class ConVarRef {
public:
    explicit ConVarRef(const char* pName); // src: client.dll:0xbf9740
    ~ConVarRef();                          // src: client.dll:0xbf98e0

    void SetValue(const char* pValue) { m_pConVar->SetValue(pValue); }
    void SetValue(float flValue) { m_pConVar->SetValue(flValue); }
    float GetFloat() const { return m_pConVarState->m_fValue; }

    IConVar* m_pConVar;     // +0x00
    ConVar* m_pConVarState; // +0x08
};
static_assert(sizeof(ConVarRef) == 0x10, "ConVarRef size");
