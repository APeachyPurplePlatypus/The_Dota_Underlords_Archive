#pragma once
// src: RTTI (.?AVConVar_m_pitch@@ in client.dll:0x82e4e0)
//      str "sv_cheats" @ 0xe376d0; floats 0.022f @ 0xecea00, -0.022f @ 0xecf02c
// Canonical Source 2 ConVar_m_pitch header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

struct CMpitchConVarValue {
    uint8_t m_Opaque00[0x54]; // +0x00..+0x54 // RULE-EXCEPTION: filler-member, opaque ConVar value prefix before float/int values (+0x54)
    float m_flValue;          // +0x54
    int32_t m_nValue;         // +0x58
};
static_assert(offsetof(CMpitchConVarValue, m_flValue) == 0x54, "CMpitchConVarValue::m_flValue");
static_assert(offsetof(CMpitchConVarValue, m_nValue) == 0x58, "CMpitchConVarValue::m_nValue");

struct CMpitchConVarRef {
    uint8_t m_Opaque00[0x38];     // +0x00..+0x38 // RULE-EXCEPTION: filler-member, opaque ConVar header before m_pParent (+0x38)
    CMpitchConVarValue* m_pParent; // +0x38
};
static_assert(offsetof(CMpitchConVarRef, m_pParent) == 0x38, "CMpitchConVarRef::m_pParent");

class IMpitchCvarSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual CMpitchConVarRef* FindVar(const char* pszName); // slot 19 (+0x98)
};

extern IMpitchCvarSystem* g_pMpitchCvarSystem; // src: client.dll:0x111bb48
extern CMpitchConVarRef* g_pMpitchSvCheats;    // src: client.dll:0x118f360

class ConVar_m_pitch {
public:
    uint8_t m_Opaque00[0x38];      // +0x00..+0x38 // RULE-EXCEPTION: filler-member, opaque ConVar base before m_pParent (+0x38)
    CMpitchConVarValue* m_pParent; // +0x38

    float GetFloat(); // src: client.dll:0x82e4e0
};
static_assert(offsetof(ConVar_m_pitch, m_pParent) == 0x38, "ConVar_m_pitch::m_pParent");
