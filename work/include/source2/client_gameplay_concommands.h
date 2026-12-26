#pragma once
// src: str ("convert_steamid", "need steamid\n", "SteamID %llu %s\n", "-attack", "impulse",
//           "+camdistance", "vr_haptics_play_effect_number", "vr_haptics_play_pulse",
//           "perfvisualbenchmark", "perfvisualbenchmark_abort",
//           "cancelselect", "host_timescale 0.0001", "host_timescale 0", "toggleconsole" in client.dll)
//      imp (tier0.dll!Msg, Plat_ScreenToWindowCoords; steam_api64.dll!SteamInternal_ContextInit)
//      disasm client.dll:0x81fcc0, 0x8278d0, 0x827920, 0x82ad60, 0x83a750, 0x83a7e0,
//             0x86f200, 0x86f290
// Canonical Source 2 client gameplay/input/camera/VR-haptics/benchmark ConCommand declarations
// (reads client_command_args.h, client_engine_concommands.h 100% read-only).

#include "client_controller_haptics_manager.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include "client_command_args.h"
#include "client_engine_concommands.h"

extern "C" {
__declspec(dllimport) void Plat_ScreenToWindowCoords(void* pWindow, int32_t* pX, int32_t* pY);
__declspec(dllimport) void** SteamInternal_ContextInit(void* pContextInitData);
}

// SteamID conversion helpers (client.dll:0x81fcc0)
class ISteamUtilsConnectedUniverse {
public:
    virtual void v0();
    virtual void v1();
    virtual uint32_t GetConnectedUniverse(); // slot 2 (+0x10)
};

struct CSteamIDBitFields {
    uint32_t m_unAccountID : 32;
    uint32_t m_unAccountInstance : 20;
    uint32_t m_EAccountType : 4;
    uint32_t m_EUniverse : 8;
};
static_assert(sizeof(CSteamIDBitFields) == 8, "CSteamIDBitFields size");

union CSteamIDValue {
    CSteamIDBitFields m_comp;
    uint64_t m_unAll64Bits;
};

struct CSteamIDArg {
    CSteamIDValue m_steamid;

    CSteamIDArg() {
        m_steamid.m_comp.m_unAccountID = 0;
        m_steamid.m_comp.m_EAccountType = 0;
        m_steamid.m_comp.m_EUniverse = 0;
        m_steamid.m_comp.m_unAccountInstance = 0;
    }

    void SetFromString(const char* pszSteamID, uint32_t eDefaultUniverse); // src: client.dll:0xaa1a20
    const char* Render() const;                                            // src: client.dll:0xaa1800
};
static_assert(sizeof(CSteamIDArg) == 8, "CSteamIDArg size");

extern uint32_t g_eCachedSteamUniverse;      // src: client.dll:0x118e7f8
extern uint8_t g_SteamUtilsContextInitData;  // src: client.dll:0x1052d50

// Client key input & impulse helpers (client.dll:0x8278d0, 0x827920)
struct CClientKeyButton;
extern CClientKeyButton g_KeyButtonAttack;   // src: client.dll:0x1142148
extern int32_t g_nAttackKeyCounters[];       // src: client.dll:0x11623f8
extern int32_t g_nImpulseCommands[];         // src: client.dll:0x11420c4
extern void KeyButtonUp(const CCommandContext& ctx, int32_t nSlot, CClientKeyButton* pBtn, const char* pszKey); // src: client.dll:0x826d90

// Third-person camera distance move helpers (client.dll:0x82ad60)
class IClientInputCursor {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56();
    virtual void GetMousePosition(int32_t* pX, int32_t* pY, int32_t nMode); // slot 57 (+0x1c8)
};

class IClientEngineCmdWindow {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035();
    virtual void ClientCmd(const char* pszCmd); // slot 36 (+0x120)
    virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111();
    virtual void* GetMainWindow(); // slot 112 (+0x380)
};

struct CClientHudScaleInfo {
    int32_t m_nFlags;  // +0x00
    float m_flScale;   // +0x04
};
static_assert(offsetof(CClientHudScaleInfo, m_flScale) == 4, "CClientHudScaleInfo::m_flScale");

struct CCamMouseMoveFlags {
    bool m_bMouseMove;     // +0x00 (0x1158ada)
    bool m_bDistanceMove;  // +0x01 (0x1158adb)
};

extern IClientInputCursor* g_pClientInputCursor;        // src: client.dll:0x111bc88
extern IClientEngineCmdWindow* g_pClientEngineCmdWin;   // src: client.dll:0x118e828
extern CClientHudScaleInfo* GetClientHudScale(int32_t nSplitSlot); // src: client.dll:0x8b14e0
extern bool g_bCamMouseActive;                          // src: client.dll:0x1158ad8
extern CCamMouseMoveFlags g_CamMouseFlags;              // src: client.dll:0x1158ada
extern int32_t g_nCamScaledMouseX;                      // src: client.dll:0x1158aec
extern int32_t g_nCamScaledMouseY;                      // src: client.dll:0x1158af0
extern int32_t g_nCamRawMouseX;                         // src: client.dll:0x1158af4
extern int32_t g_nCamRawMouseY;                         // src: client.dll:0x1158af8

// The VR haptics commands (client.dll:0x83a750, 0x83a7e0) use g_ControllerHapticsManager of client_controller_haptics_manager.h.

// Performance visual benchmark helpers (client.dll:0x86f200, 0x86f290)
class CPerfVisualBenchmark;
extern CPerfVisualBenchmark g_PerfVisualBenchmark;      // src: client.dll:0x10bed20
extern bool g_bPerfBenchmarkActive;                     // src: client.dll:0x10bed50
extern int32_t g_nPerfBenchmarkCurRun;                  // src: client.dll:0x10bed54
extern float g_flPerfBenchmarkNextTime;                 // src: client.dll:0x10bed58
extern bool g_bPerfBenchmarkSavedDrawHud;               // src: client.dll:0x10bed64
extern bool g_bPerfBenchmarkFirstFrame;                 // src: client.dll:0x10bed65
extern CClientConVarRef g_cDrawHudConVar;               // src: client.dll:0x116f8c0
extern float* g_pPerfBenchmarkCurTime;                  // src: client.dll:0x105fa28
extern void PerfVisualBenchmark_PrintResults(CPerfVisualBenchmark* pBench); // src: client.dll:0x86f9e0

// 8 Client gameplay / input / camera / VR-haptics / benchmark ConCommand callbacks
void ConCmd_convert_steamid(const CCommandContext& ctx, const CCommand& args);                // src: client.dll:0x81fcc0
void ConCmd_attack_up(const CCommandContext& ctx, const CCommand& args);                      // src: client.dll:0x8278d0
void ConCmd_impulse(const CCommandContext& ctx, const CCommand& args);                        // src: client.dll:0x827920
void ConCmd_camdistance_down();                                                               // src: client.dll:0x82ad60
void ConCmd_vr_haptics_play_effect_number(const CCommandContext& ctx, const CCommand& args);  // src: client.dll:0x83a750
void ConCmd_vr_haptics_play_pulse(const CCommandContext& ctx, const CCommand& args);          // src: client.dll:0x83a7e0
void ConCmd_perfvisualbenchmark(const CCommandContext& ctx, const CCommand& args);            // src: client.dll:0x86f200
void ConCmd_perfvisualbenchmark_abort(const CCommandContext& ctx, const CCommand& args);      // src: client.dll:0x86f290
