#pragma once
// src: RTTI (.?AVClientModeShared@@, .?AVIClientMode@@ in client.dll;
//      str "map_shutdown" @ 0xe80e20, str "game_newmap" @ 0xd64378,
//      str "mapname" @ 0xe80e18, str "transition" @ 0xe6c768)
// Canonical Source 2 ClientModeShared & IClientMode header shared across
// client.dll:0x830580_ClientModeShared_StraightLine.cpp and 0x82f2a0_ClientModeShared.cpp.

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

struct SplitScreenSlot_t {
    int32_t m_nValue;
    SplitScreenSlot_t() : m_nValue(-1) {}
    explicit SplitScreenSlot_t(int32_t v) : m_nValue(v) {}
};
static_assert(sizeof(SplitScreenSlot_t) == 4, "SplitScreenSlot_t size");

class IClientViewport {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053();
    virtual int KeyInput(int nSlot, int nDown, int nKeyNum, const char* pszBinding); // slot 54 (+0x1b0)
};

class IClientModeWeapon {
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
    virtual void v340(); virtual void v341(); virtual void v342(); virtual void v343(); virtual void v344(); virtual void v345(); virtual void v346(); virtual void v347(); virtual void v348(); virtual void v349();
    virtual void v350(); virtual void v351(); virtual void v352(); virtual void v353(); virtual void v354(); virtual void v355(); virtual void v356(); virtual void v357(); virtual void v358(); virtual void v359();
    virtual void v360(); virtual void v361(); virtual void v362(); virtual void v363(); virtual void v364(); virtual void v365(); virtual void v366(); virtual void v367(); virtual void v368(); virtual void v369();
    virtual void v370(); virtual void v371(); virtual void v372(); virtual void v373(); virtual void v374(); virtual void v375(); virtual void v376(); virtual void v377(); virtual void v378(); virtual void v379();
    virtual void v380(); virtual void v381(); virtual void v382(); virtual void v383(); virtual void v384(); virtual void v385(); virtual void v386(); virtual void v387(); virtual void v388(); virtual void v389();
    virtual void v390(); virtual void v391(); virtual void v392(); virtual void v393(); virtual void v394(); virtual void v395(); virtual void v396(); virtual void v397(); virtual void v398(); virtual void v399();
    virtual void OnViewPre(void* pA, void* pB);  // slot 400 (+0xc80)
    virtual void OnViewPost(void* pA, void* pB); // slot 401 (+0xc88)
    virtual int KeyInput(int nDown, int nKeyNum, const char* pszBinding); // slot 402 (+0xc90): called by client.dll:0x82fb3b (Source SDK name)
};

class C_LocalPlayerDispatch {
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
    virtual void v280(); virtual void v281(); virtual void v282(); virtual void v283(); virtual void v284(); virtual void v285(); virtual void v286(); virtual void v287();
    virtual IClientModeWeapon* GetActiveWeapon(); // slot 288 (+0x900)
    virtual void v289(); virtual void v290(); virtual void v291(); virtual void v292(); virtual void v293(); virtual void v294(); virtual void v295(); virtual void v296(); virtual void v297(); virtual void v298();
    virtual void v299(); virtual void v300(); virtual void v301(); virtual void v302(); virtual void v303(); virtual void v304(); virtual void v305(); virtual void v306(); virtual void v307(); virtual void v308();
    virtual void v309(); virtual void v310(); virtual void v311(); virtual void v312(); virtual void v313(); virtual void v314(); virtual void v315();
    virtual void OnClientModeEvent(void* pArg1, void* pArg2); // slot 316 (+0x9e0)
    virtual bool HandleInput(void* pA, void* pB, void* pC);   // slot 317 (+0x9e8)
    virtual void v318(); virtual void v319(); virtual void v320(); virtual void v321(); virtual void v322(); virtual void v323();
    virtual void OnViewPre(void* pA, void* pB);  // slot 324 (+0xa20)
    virtual void OnViewPost(void* pA, void* pB); // slot 325 (+0xa28)
    virtual void v326();
    virtual int GetObserverMode(); // slot 327 (+0xa38), as in C_BasePlayer
};
extern C_LocalPlayerDispatch* g_pLocalPlayers[4]; // src: client.dll:0x11622d8

class C_DrawableEntity : public C_BaseEntity {
public:
    // Slots 205..250 of the entity classes this view stands for.
    virtual void v205(); virtual void v206(); virtual void v207(); virtual void v208(); virtual void v209(); virtual void v210(); virtual void v211(); virtual void v212(); virtual void v213(); virtual void v214(); virtual void v215(); virtual void v216(); virtual void v217(); virtual void v218(); virtual void v219(); virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223(); virtual void v224(); virtual void v225(); virtual void v226(); virtual void v227(); virtual void v228(); virtual void v229(); virtual void v230(); virtual void v231(); virtual void v232(); virtual void v233(); virtual void v234(); virtual void v235(); virtual void v236(); virtual void v237(); virtual void v238(); virtual void v239(); virtual void v240(); virtual void v241(); virtual void v242(); virtual void v243(); virtual void v244(); virtual void v245(); virtual void v246(); virtual void v247(); virtual void v248(); virtual void v249(); virtual void v250();
    virtual void v251(); virtual void v252(); virtual void v253(); virtual void v254(); virtual void v255(); virtual void v256(); virtual void v257(); virtual void v258(); virtual void v259(); virtual void v260();
    virtual void v261(); virtual void v262(); virtual void v263(); virtual void v264(); virtual void v265(); virtual void v266(); virtual void v267(); virtual void v268(); virtual void v269(); virtual void v270();
    virtual void v271(); virtual void v272(); virtual void v273(); virtual void v274(); virtual void v275(); virtual void v276(); virtual void v277(); virtual void v278(); virtual void v279(); virtual void v280();
    virtual void v281(); virtual void v282(); virtual void v283(); virtual void v284(); virtual void v285(); virtual void v286(); virtual void v287(); virtual void v288(); virtual void v289(); virtual void v290();
    virtual void v291(); virtual void v292(); virtual void v293(); virtual void v294(); virtual void v295(); virtual void v296(); virtual void v297(); virtual void v298(); virtual void v299(); virtual void v300();
    virtual void v301(); virtual void v302(); virtual void v303(); virtual void v304(); virtual void v305(); virtual void v306(); virtual void v307(); virtual void v308(); virtual void v309(); virtual void v310();
    virtual void v311(); virtual void v312(); virtual void v313(); virtual void v314(); virtual void v315(); virtual void v316(); virtual void v317(); virtual void v318(); virtual void v319(); virtual void v320();
    virtual void v321(); virtual void v322(); virtual void v323(); virtual void v324(); virtual void v325(); virtual void v326(); virtual void v327(); virtual void v328(); virtual void v329(); virtual void v330();
    virtual void v331(); virtual void v332(); virtual void v333(); virtual void v334(); virtual void v335(); virtual void v336(); virtual void v337(); virtual void v338(); virtual void v339(); virtual void v340();
    virtual void v341(); virtual void v342(); virtual void v343(); virtual void v344(); virtual void v345();
    virtual bool ShouldDrawLocalPlayer(); // slot 346 (+0xad0)
};

// Source SDK shareddefs.h AudioState_t, here with the two view records CSource2Client slot 88 (client.dll:0x81d3de) fills.
struct AudioState_t {
    Vector m_Origin;         // +0x00
    QAngle m_Angles;         // +0x0c
    Vector m_vecListenerA;   // +0x18 guess: name
    Vector m_vecListenerB;   // +0x24 guess: name
};

struct CHLTVViewSetup;

class Vector4D;

class IClientMode {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void LevelShutdown(); // slot 5 (+0x28) guess: name (Source SDK call order in the client's level shutdown, client.dll:0x77790a)
    virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010();
    virtual void CheckScreenSizeChanged(bool bForce); // slot 11 (+0x58)
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016();
    virtual void OverrideView(CHLTVViewSetup* pSetup); // slot 17 (+0x88) (Source SDK name): client.dll:0x82f320
    virtual void v018();
    virtual void OverrideAudioState(AudioState_t* pAudioState); // slot 19 (+0x98) (Source SDK name): client.dll:0x82f760
    virtual int32_t HandleKeyInput(int32_t nDown, int32_t nKeyNum, const char* pszBinding); // slot 20 (+0xa0) guess: name (SDK KeyInput arguments)
    virtual void v021();
    virtual void StartMessageMode(int iMessageModeType); // slot 22 (+0xb0): called by client.dll:0x82fa54 (Source SDK name)
    virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040();
    virtual void OnColorCorrectionRemoved(class C_ColorCorrection* pColorCorrection); // slot 41 (+0x148) guess: name; called by C_ColorCorrection::UpdateOnRemove (client.dll:0x7ef242)
    virtual void v042(); virtual void v043();
    virtual int HudElementKeyInput(int nDown, int nKeyNum, const char* pszBinding); // slot 44 (+0x160): called by client.dll:0x82fab1 (Source SDK name)
    virtual Vector4D GetGlowColor(C_BaseModelEntity* pEntity); // src: guess - slot 45, client.dll:0x82612a
    virtual SplitScreenSlot_t GetSplitScreenPlayerSlot(); // slot 46 (+0x170)
    virtual void v047(); virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void UpdateClientMode(); // slot 52 (+0x1a0) public Source SDK IClientMode::Update (distinct name preserves non-virtual ClientModeShared::Update mangling)
    virtual void v053(); virtual void v054(); virtual void v055(); virtual void v056();
    virtual void v057();
    virtual void OnScreenSizeChanged(int nArg); // slot 58 (+0x1d0)
    virtual int HandleSpectatorKeyInput(int nDown, int nKeyNum, const char* pszBinding); // slot 59 (+0x1d8): called by client.dll:0x82fb0e (Source SDK name)
    virtual void v060();
    virtual void OnLevelInitInternal(); // slot 61 (+0x1e8)
};

extern IClientMode* g_pClientMode; // src: client.dll:0x1162128

class IClientModeEventListener {
public:
    virtual void OnEventSplitScreenSlot();
};

void ClearKeyValuesCache(); // src: client.dll:0x8187e0, empties a map; name: public SDK cdll_client_int.cpp (CHLClient::Shutdown calls it at the same place)

class ClientModeShared : public IClientMode, public IClientModeEventListener {
public:
    inline C_LocalPlayerDispatch* GetActiveLocalPlayer() {
        SplitScreenSlot_t slot = GetSplitScreenPlayerSlot();
        return (slot.m_nValue == -1) ? g_pLocalPlayers[0] : g_pLocalPlayers[slot.m_nValue];
    }

    virtual int GetSplitScreenSlotInt();
    void OnEventSplitScreenSlot() override;
    void OverrideView(CHLTVViewSetup* pSetup) override; // client.dll:0x82f320
    int32_t HandleKeyInput(int32_t nDown, int32_t nKeyNum, const char* pszBinding) override; // client.dll:0x82f9e0
    virtual void UpdateViewportSize();
    virtual void LevelShutdown();
    virtual void CheckScreenSizeChanged(bool bForce);
    virtual void DispatchToLocalPlayer(void* pArg1, void* pArg2);
    virtual bool ShouldDrawEntity(C_DrawableEntity* pEnt);
    virtual int KeyInput(int nDown, int nKeyNum, const char* pszBinding);

    bool KeyInput(void* pA, void* pB, void* pC);
    void OverrideViewPre(void* pA, void* pB);
    void OverrideViewPost(void* pA, void* pB);
    void LevelInit(const char* pszNewMap);
    void Update(); // slot 52 (+0x1a0): client.dll:0x82f920 (Source SDK name; the cl_drawhud test opens the SDK body)

    void* m_pChatElement;         // +0x10
    int32_t m_nModeFlags;         // +0x18
    int32_t m_nViewportWidth;     // +0x1c
    int32_t m_nViewportHeight;    // +0x20
    bool m_bLayoutDirty;          // +0x24
    bool m_bInGame;               // +0x25 (holds cl_drawhud, client.dll:0x82f920)
    uint16_t m_nLayoutAlign;      // +0x26
    IClientViewport* m_pViewport; // +0x28
};

// src: RTTI .?AVClientModeDACNormal@@ (vtable client.dll:0xe2e2b8)
class ClientModeDACNormal : public ClientModeShared {
public:
    void v002() override; // slot 2: client.dll:0x65f390; IClientMode declares the slot without a name yet
    void OverrideView(CHLTVViewSetup* pSetup) override; // slot 17 (+0x88): client.dll:0x65f430
    void Update(); // slot 52 (+0x1a0): client.dll:0x65f650
};
static_assert(offsetof(ClientModeShared, m_nViewportWidth) == 0x1c, "ClientModeShared::m_nViewportWidth offset");
static_assert(offsetof(ClientModeShared, m_nViewportHeight) == 0x20, "ClientModeShared::m_nViewportHeight offset");
static_assert(offsetof(ClientModeShared, m_pViewport) == 0x28, "ClientModeShared::m_pViewport offset");
