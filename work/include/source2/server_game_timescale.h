#pragma once
// src: RTTI (.?AVCGameTimescale@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!V_stricmp_fast); str ("FCVAR_NEVER_AS_STRING");
//      reads entity_common.h read-only.
// Standalone Source 2 server CGameTimescale header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "entity_common.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
}

namespace GameTimescaleDetail {

class IEngineTimescaleServer {
public:
    virtual void Es00(); virtual void Es01(); virtual void Es02(); virtual void Es03();
    virtual void Es04(); virtual void Es05(); virtual void Es06(); virtual void Es07();
    virtual void Es08(); virtual void Es09(); virtual void Es10(); virtual bool IsPaused(); // slot 11 (+0x58)
    virtual void Es12(); virtual void Es13(); virtual void Es14(); virtual void Es15();
    virtual void Es16(); virtual void Es17(); virtual void Es18(); virtual void Es19();
    virtual void Es20(); virtual void Es21(); virtual void Es22(); virtual void Es23();
    virtual void Es24(); virtual void Es25(); virtual void Es26(); virtual void Es27();
    virtual void Es28(); virtual void Es29(); virtual void Es30(); virtual void Es31();
    virtual void Es32(); virtual void Es33(); virtual void Es34(); virtual void Es35();
    virtual void Es36(); virtual void Es37(); virtual void Es38(); virtual void Es39();
    virtual void Es40(); virtual void Es41(); virtual void Es42(); virtual void Es43();
    virtual void Es44(); virtual void Es45(); virtual void Es46(); virtual void Es47();
    virtual void Es48(); virtual void Es49(); virtual void Es50(); virtual void Es51();
    virtual void Es52(); virtual void Es53(); virtual void Es54(); virtual void Es55();
    virtual void Es56(); virtual void Es57(); virtual void Es58(); virtual void Es59();
    virtual void Es60(); virtual void Es61(); virtual void Es62(); virtual void Es63();
    virtual void SetTimescale(float flTimescale); // slot 64 (+0x200)
};

class ITimescaleGameRules {
public:
    virtual void Gr000(); virtual void Gr001(); virtual void Gr002(); virtual void Gr003();
    virtual void Gr004(); virtual void Gr005(); virtual void Gr006(); virtual void Gr007();
    virtual void Gr008(); virtual void Gr009(); virtual void Gr010(); virtual void Gr011();
    virtual void Gr012(); virtual void Gr013(); virtual void Gr014(); virtual void Gr015();
    virtual void Gr016(); virtual void Gr017(); virtual void Gr018(); virtual void Gr019();
    virtual void Gr020(); virtual void Gr021(); virtual void Gr022(); virtual void Gr023();
    virtual void Gr024(); virtual void Gr025(); virtual void Gr026(); virtual void Gr027();
    virtual void Gr028(); virtual void Gr029(); virtual void Gr030(); virtual void Gr031();
    virtual void Gr032(); virtual void Gr033(); virtual void Gr034(); virtual void Gr035();
    virtual void Gr036(); virtual void Gr037(); virtual void Gr038(); virtual void Gr039();
    virtual void Gr040(); virtual void Gr041(); virtual void Gr042(); virtual void Gr043();
    virtual void Gr044(); virtual void Gr045(); virtual void Gr046(); virtual void Gr047();
    virtual void Gr048(); virtual void Gr049(); virtual void Gr050(); virtual void Gr051();
    virtual void Gr052(); virtual void Gr053(); virtual void Gr054(); virtual void Gr055();
    virtual void Gr056(); virtual void Gr057(); virtual void Gr058(); virtual void Gr059();
    virtual void Gr060(); virtual void Gr061(); virtual void Gr062(); virtual void Gr063();
    virtual void Gr064(); virtual void Gr065(); virtual void Gr066(); virtual void Gr067();
    virtual void Gr068(); virtual void Gr069(); virtual void Gr070(); virtual void Gr071();
    virtual void Gr072(); virtual void Gr073(); virtual void Gr074(); virtual void Gr075();
    virtual void Gr076(); virtual void Gr077(); virtual void Gr078(); virtual void Gr079();
    virtual void Gr080(); virtual void Gr081(); virtual void Gr082(); virtual void Gr083();
    virtual void Gr084(); virtual void Gr085(); virtual void Gr086(); virtual void Gr087();
    virtual void Gr088(); virtual void Gr089(); virtual void Gr090(); virtual void Gr091();
    virtual void Gr092(); virtual void Gr093(); virtual void Gr094(); virtual void Gr095();
    virtual void Gr096(); virtual void Gr097(); virtual void Gr098(); virtual void Gr099();
    virtual void Gr100(); virtual void Gr101(); virtual void Gr102(); virtual void Gr103();
    virtual void Gr104(); virtual void Gr105(); virtual void Gr106(); virtual void Gr107();
    virtual void Gr108(); virtual void Gr109(); virtual void Gr110(); virtual void Gr111();
    virtual void Gr112(); virtual void Gr113(); virtual void Gr114(); virtual void Gr115();
    virtual void Gr116(); virtual void Gr117(); virtual void Gr118(); virtual void Gr119();
    virtual void Gr120(); virtual void Gr121(); virtual void Gr122(); virtual void Gr123();
    virtual void Gr124(); virtual void Gr125(); virtual void Gr126(); virtual void Gr127();
    virtual void Gr128(); virtual void Gr129(); virtual void Gr130(); virtual void Gr131();
    virtual void Gr132(); virtual void Gr133(); virtual void Gr134(); virtual void Gr135();
    virtual void Gr136(); virtual void Gr137(); virtual void Gr138();
    virtual void OnTimescaleChanged(); // slot 139 (+0x458)
};

struct CConVarStringState {
    virtual ~CConVarStringState();
    void* m_pNext;               // +0x08
    bool m_bRegistered;          // +0x10
    const char* m_pszName;       // +0x18
    const char* m_pszHelpString; // +0x20
    uint64_t m_nFlags;           // +0x28
    void* m_pIConVarVtable;      // +0x30
    void* m_pParent;             // +0x38
    const char* m_pszDefaultVal; // +0x40
    const char* m_pszString;     // +0x48
};
static_assert(offsetof(CConVarStringState, m_pszString) == 0x48, "CConVarStringState::m_pszString");

struct CHostTimescaleConVar {
    uint64_t m_nFlags;            // +0x00
    uint64_t m_nMeta08;           // +0x08
    CConVarStringState* m_pState; // +0x10
};
static_assert(offsetof(CHostTimescaleConVar, m_pState) == 0x10, "CHostTimescaleConVar::m_pState");

extern IEngineTimescaleServer* g_pTimescaleEngineServer; // src: server.dll:0x12b5fb8
// Start of the global variables. src: public SDK globalvars_base.h
struct GlobalVars_t {
    float realtime; // +0x00
};
extern GlobalVars_t* gpGlobals; // src: server.dll:0x125e630

extern ITimescaleGameRules* g_pTimescaleGameRules;       // src: server.dll:0x12b5fc0
extern CHostTimescaleConVar g_HostTimescaleConVar;       // src: server.dll:0x1282478

} // namespace GameTimescaleDetail

// ---- CGameTimescale ----
class CGameTimescale {
public:
    virtual ~CGameTimescale();

    void UpdateTimescale(); // server.dll:0x846440 (317 B), slot 25; public SDK name
    bool ResetTimescale(); // server.dll:0x8463a0 (77 B)

    void* m_pSystemHost;           // +0x08
    int32_t m_nSystemState;        // +0x10
    float m_flDesiredTimescale;    // +0x14
    float m_flCurrentTimescale;    // +0x18
    float m_flVelocity;            // +0x1c
    float m_flAcceleration;        // +0x20
    float m_flMinBlendRate;        // +0x24
    float m_flBlendDeltaMultiplier; // +0x28
    float m_flLastBlendTime;       // +0x2c real time of the last update, 0: no blend yet
};
static_assert(offsetof(CGameTimescale, m_flDesiredTimescale) == 0x14, "m_flDesiredTimescale");
static_assert(offsetof(CGameTimescale, m_flMinBlendRate) == 0x24, "m_flMinBlendRate");
static_assert(offsetof(CGameTimescale, m_flBlendDeltaMultiplier) == 0x28, "m_flBlendDeltaMultiplier");
static_assert(offsetof(CGameTimescale, m_flLastBlendTime) == 0x2c, "m_flLastBlendTime");

void HostTimescaleChangedCallback(void* pConVar, const char* pszOldValue); // server.dll:0x846220 (98 B)
