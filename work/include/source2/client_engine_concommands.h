#pragma once
// src: str ("url_execute" @ 0xd6de28, "//" @ 0xd6de20, "r_DotaSpecificCulling is %s\n",
//           "usage - ar_fade_in <duration in seconds>\n\tSpecify negative seconds to keep faded out.\n",
//           "cl_updatevisibility", "cam_command <0, 1, or 2>\n", "firstperson", "thirdpersonshoulder",
//           "vr_haptics_list_effects", "Found %d haptic effects\n" @ 0xe879c8, "\t%d: %s\n" @ 0xe87948,
//           "CVoiceStatus::HandleReqStateMsg\n", "video_mode_screenshots" in client.dll)
//      imp (tier0.dll!Msg, Warning, V_atoi, V_atof, Plat_FloatTime,
//           LoggingSystem_IsChannelEnabled, LoggingSystem_Log)
//      disasm client.dll:0x293c20, 0x6ceda0, 0x748ee0, 0x7c5ee0,
//             0x82aab0, 0x82ab70, 0x82abd0, 0x83a510, 0x8adc70, 0x8b7460
// Canonical Source 2 client engine/camera/visibility/VR-haptics/voice ConCommand & helper declarations
// (reads concommand_base.h, tier1_containers.h, client_entities.h 100% read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "client_command_args.h"
#include "concommand_base.h"
#include "tier1_containers.h"
#include "client_entities.h"

extern "C" {
__declspec(dllimport) void Msg(const char* pMsg, ...);
__declspec(dllimport) void Warning(const char* pMsg, ...);
__declspec(dllimport) int V_atoi(const char* pStr);
__declspec(dllimport) double V_atof(const char* pStr);
__declspec(dllimport) double Plat_FloatTime();
}

// URL protocol executor (client.dll:0x1183018)
class IClientURLHandler {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void ExecuteURL(const char* pszPayload); // slot 27 (+0xd8)
};
extern IClientURLHandler* g_pClientURLHandler; // src: client.dll:0x1183018

// Client entity list global for cl_updatevisibility (reuses frozen client_entities.h CClientEntityIterator & C_BaseEntity)
extern void* g_pClientEntityListForVis; // src: client.dll:0x111b040

// Client camera ConVarRef & local player camera control (client.dll:0x82aab0, 0x82ab70, 0x82abd0, 0x6ceda0, 0x8adc70)
// Frozen concommand_base.h ConVar leaves +0x48..+0x70 as opaque m_unk48[0x28]; derive directly from
// ConCommandBase + IConVarData to expose authentic m_nValue (+0x58) without editing frozen headers or casting.
class CClientConVarState : public ConCommandBase, public IConVarData {
public:
    CClientConVarState* m_pParent;  // +0x38
    const char* m_pszDefaultValue;  // +0x40
    const char* m_pszString;        // +0x48
    int32_t m_nStringLength;        // +0x50
    float m_flValue;                // +0x54
    int32_t m_nValue;               // +0x58
};
static_assert(offsetof(CClientConVarState, m_nValue) == 0x58, "CClientConVarState::m_nValue");

struct CClientConVarRef {
    void* m_pConVar;                      // +0x00
    CClientConVarState* m_pConVarState;   // +0x08

    void SetValue(int32_t nVal);          // src: client.dll:0xbfad70
    void SetValue(const char* pszVal);    // src: client.dll:0xbfad90
    const char* GetDefault() const;       // src: client.dll:0xbfa260
    int32_t GetInt() const { return m_pConVarState->m_nValue; }
};
static_assert(sizeof(CClientConVarRef) == 0x10, "CClientConVarRef size");

class IClientCameraLocalPlayer {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149();
    virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169();
    virtual void v170(); virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183(); virtual void v184(); virtual void v185(); virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189();
    virtual void v190(); virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195(); virtual void v196(); virtual void v197(); virtual void v198(); virtual void v199();
    virtual void v200(); virtual void v201(); virtual void v202(); virtual void v203(); virtual void v204(); virtual void v205(); virtual void v206(); virtual void v207(); virtual void v208(); virtual void v209();
    virtual void v210(); virtual void v211(); virtual void v212(); virtual void v213(); virtual void v214(); virtual void v215(); virtual void v216(); virtual void v217(); virtual void v218(); virtual void v219();
    virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223(); virtual void v224(); virtual void v225(); virtual void v226(); virtual void v227(); virtual void v228(); virtual void v229();
    virtual void v230(); virtual void v231(); virtual void v232(); virtual void v233(); virtual void v234(); virtual void v235(); virtual void v236(); virtual void v237(); virtual void v238(); virtual void v239();
    virtual void v240(); virtual void v241(); virtual void v242(); virtual void v243(); virtual void v244(); virtual void v245(); virtual void v246(); virtual void v247(); virtual void v248(); virtual void v249();
    virtual void v250(); virtual void v251(); virtual void v252(); virtual void v253(); virtual void v254(); virtual void v255(); virtual void v256(); virtual void v257(); virtual void v258(); virtual void v259();
    virtual void v260(); virtual void v261(); virtual void v262(); virtual void v263(); virtual void v264(); virtual void v265(); virtual void v266(); virtual void v267(); virtual void v268(); virtual void v269();
    virtual void v270(); virtual void v271(); virtual void v272(); virtual void v273(); virtual void v274(); virtual void v275(); virtual void v276(); virtual void v277(); virtual void v278(); virtual void v279();
    virtual void v280(); virtual void v281(); virtual void v282(); virtual void v283(); virtual void v284(); virtual void v285(); virtual void v286(); virtual void v287(); virtual void v288(); virtual void v289();
    virtual void v290(); virtual void v291(); virtual void v292(); virtual void v293(); virtual void v294(); virtual void v295(); virtual void v296(); virtual void v297(); virtual void v298(); virtual void v299();
    virtual void v300(); virtual void v301(); virtual void v302(); virtual void v303(); virtual void v304(); virtual void v305(); virtual void v306(); virtual void v307(); virtual void v308(); virtual void v309();
    virtual void v310(); virtual void v311(); virtual void v312(); virtual void v313(); virtual void v314(); virtual void v315(); virtual void v316(); virtual void v317(); virtual void v318(); virtual void v319();
    virtual void v320(); virtual void v321(); virtual void v322(); virtual void v323(); virtual void v324(); virtual void v325(); virtual void v326(); virtual void v327(); virtual void v328(); virtual void v329();
    virtual void v330(); virtual void v331(); virtual void v332(); virtual void v333(); virtual void v334(); virtual void v335(); virtual void v336(); virtual void v337(); virtual void v338(); virtual void v339();
    virtual void v340(); virtual void v341(); virtual void v342(); virtual void v343(); virtual void v344();
    virtual void SetThirdPersonMode(bool bEnabled); // slot 345 (+0xac8)
};

extern IClientCameraLocalPlayer* g_pCameraLocalPlayer;     // src: client.dll:0x11622d8
extern bool g_bThirdPersonActive;                          // src: client.dll:0x1158ad9
extern int32_t g_nThirdPersonCameraMode;                   // src: client.dll:0x1158b20
extern CClientConVarRef g_cDotaSpecificCulling;            // src: client.dll:0x115f110
extern CClientConVarRef g_cThirdPersonShoulder;            // src: client.dll:0x116d6d0
extern CClientConVarRef g_cCamIdealYawDefaultSource;       // src: client.dll:0x116d070
extern CClientConVarRef g_cCamIdealYawTarget;              // src: client.dll:0x116d0a0
extern CClientConVarRef g_cVoiceStatusDebug;               // src: client.dll:0x117e0a0

// VR haptics effects list (client.dll:0x83a510)
struct CVRHapticEffectDesc {
    CUtlString m_Name;     // +0x00
    uint32_t m_nNameHash;  // +0x08 compared with effect_name_hash_code of the user message (client.dll:0x83a484)
};

extern int32_t g_nClientGeneralLogChannel;                // src: client.dll:0x115ac8c
extern CUtlVector<CVRHapticEffectDesc*> g_VRHapticEffects; // src: client.dll:0x10bdb18

// Voice status & HUD screenshot helpers (client.dll:0x8adc70, 0x8b7460; forward-declares CVoiceStatus for 0 ODR)
class CVoiceStatus;
extern void VoiceStatus_UpdateServerState(CVoiceStatus* pStatus, bool bForce); // src: client.dll:0x8ad760
void VoiceStatus_HandleReqStateMsg(CVoiceStatus* pStatus);                     // src: client.dll:0x8adc70

extern void* GetClientHud(int32_t nSplitSlot);        // src: client.dll:0x8b14e0
extern void HudTakeVideoModeScreenshots(void* pHud);  // src: client.dll:0x8b7140

// 9 Engine / Camera / Visibility / VR-Haptics / Video ConCommand callbacks
void ConCmd_url_execute(const CCommandContext& ctx, const CCommand& args);                // src: client.dll:0x293c20
void ConCmd_toggle_dota_specific_culling(const CCommandContext& ctx, const CCommand& args); // src: client.dll:0x6ceda0
void ConCmd_ar_fade_in(const CCommandContext& ctx, const CCommand& args);                 // src: client.dll:0x748ee0
void ConCmd_cl_updatevisibility(const CCommandContext& ctx, const CCommand& args);        // src: client.dll:0x7c5ee0
void ConCmd_cam_command(const CCommandContext& ctx, const CCommand& args);                // src: client.dll:0x82aab0
void ConCmd_firstperson(const CCommandContext& ctx, const CCommand& args);                // src: client.dll:0x82ab70
void ConCmd_thirdpersonshoulder(const CCommandContext& ctx, const CCommand& args);        // src: client.dll:0x82abd0
void ConCmd_vr_haptics_list_effects(const CCommandContext& ctx, const CCommand& args);    // src: client.dll:0x83a510
void ConCmd_video_mode_screenshots(const CCommandContext& ctx, const CCommand& args);     // src: client.dll:0x8b7460
