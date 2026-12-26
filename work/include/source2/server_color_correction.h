#pragma once
// src: RTTI (.?AVCColorCorrection@@, .?AVCBaseEntity@@ in server.dll);
//      schema (work/schemas/server.dll.json CColorCorrection, sizeof 1408, 17 fields);
//      datadesc (server.dll:0x806a80: FadeInThink, FadeOutThink, InputEnable, InputDisable,
//      InputSetFadeInDuration, InputSetFadeOutDuration); Source SDK color_correction.cpp.
// Canonical Source 2 CColorCorrection header (reads server_entities.h and networkvar.h read-only).

#ifndef GAME_DLL
#define GAME_DLL
#endif

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "networkvar.h"

// src: server.dll:0x3a5ac0 (SetNextThink core taking a 32-bit think-context hash token)
struct CColorCorrectionThinkContext {
    uint32_t m_nHashCode;
};

extern void CBaseEntity_SetNextThinkToken(CBaseEntity* pEnt, float flNextThinkTime, CColorCorrectionThinkContext context); // src: server.dll:0x3a5ac0

extern const CColorCorrectionThinkContext g_hColorCorrectionFadeInThink;  // src: server.dll:0xfb6ef0 (0xed69733d = token("ColorCorrectionFadeInThink"))
extern const CColorCorrectionThinkContext g_hColorCorrectionFadeOutThink; // src: server.dll:0xfb6ef4 (0x6eff12db = token("ColorCorrectionFadeOutThink"))

class CColorCorrection : public CBaseEntity {
public:
    CColorCorrection(); // server.dll:0x807550
    typedef CColorCorrection ThisClass;

    CNetworkVar(float, m_flFadeInDuration);  // +0x440 (1088)
    CNetworkVar(float, m_flFadeOutDuration); // +0x444 (1092)
    float m_flStartFadeInWeight;             // +0x448 (1096)
    float m_flStartFadeOutWeight;            // +0x44c (1100)
    float m_flTimeStartFadeIn;               // +0x450 (1104)
    float m_flTimeStartFadeOut;              // +0x454 (1108)
    CNetworkVar(float, m_flMaxWeight);       // +0x458 (1112)
    bool m_bStartDisabled;                   // +0x45c (1116)
    CNetworkVar(bool, m_bEnabled);           // +0x45d (1117)
    CNetworkVar(bool, m_bMaster);            // +0x45e (1118)
    CNetworkVar(bool, m_bClientSide);        // +0x45f (1119)
    CNetworkVar(bool, m_bExclusive);         // +0x460 (1120)
    CNetworkVar(float, m_MinFalloff);        // +0x464 (1124)
    CNetworkVar(float, m_MaxFalloff);        // +0x468 (1128)
    CNetworkVar(float, m_flCurWeight);       // +0x46c (1132)
    char m_netlookupFilename[260];           // +0x470 (1136; schema span 264 B)
    uint32_t m_nLookupFilenameAlign;         // +0x574
    const char* m_lookupFilename;            // +0x578 (1400)

    void FadeIn();                           // src: Source SDK color_correction.cpp
    void FadeOut();                          // src: Source SDK color_correction.cpp
    void FadeInThink();                      // src: server.dll:0x807a30 (str "FadeInThink")
    void FadeOutThink();                     // src: server.dll:0x807c10 (str "FadeOutThink")
    void InputEnable(inputdata_t& inputdata);  // src: server.dll:0x807dd0 (str "InputEnable")
    void InputDisable(inputdata_t& inputdata); // src: server.dll:0x807f60 (str "InputDisable")
};
static_assert(offsetof(CColorCorrection, m_flFadeInDuration) == 0x440, "CColorCorrection::m_flFadeInDuration");
static_assert(offsetof(CColorCorrection, m_flStartFadeOutWeight) == 0x44c, "CColorCorrection::m_flStartFadeOutWeight");
static_assert(offsetof(CColorCorrection, m_bEnabled) == 0x45d, "CColorCorrection::m_bEnabled");
static_assert(offsetof(CColorCorrection, m_bClientSide) == 0x45f, "CColorCorrection::m_bClientSide");
static_assert(offsetof(CColorCorrection, m_flCurWeight) == 0x46c, "CColorCorrection::m_flCurWeight");
static_assert(offsetof(CColorCorrection, m_lookupFilename) == 0x578, "CColorCorrection::m_lookupFilename");
static_assert(sizeof(CColorCorrection) == 1408, "CColorCorrection size");
