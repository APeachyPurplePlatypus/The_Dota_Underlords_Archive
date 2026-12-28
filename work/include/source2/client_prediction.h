#pragma once
// src: RTTI (.?AVCPrediction@@, .?AVIPrediction@@ in client.dll)

#include <stddef.h>
#include <stdint.h>

#include "source2/appframework/tier_app_systems.h"
#include "client_predictables.h"

struct CPredSceneNode {
    void SetAngles(const void* pAngles); // src: client.dll:0x719710
};

class IPredCompTarget70 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void UpdateA(); // slot 5 (+0x28)
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual int32_t GetState(); // slot 41 (+0x148)
};

struct CPredCompObj40 {
    void ApplyState(int32_t nVal); // src: client.dll:0x262c50
};

struct CPredCompSub {
    uint8_t m_OpaqueHead[0x40];  // +0x00..+0x40 // RULE-EXCEPTION: filler-member, opaque component subobject prefix
    CPredCompObj40* m_pObj40;    // +0x40
    uint8_t m_OpaqueMid[0x28];   // +0x48..+0x70 // RULE-EXCEPTION: filler-member, opaque component subobject gap
    IPredCompTarget70* m_pObj70; // +0x70
};
static_assert(offsetof(CPredCompSub, m_pObj40) == 0x40, "CPredCompSub::m_pObj40");
static_assert(offsetof(CPredCompSub, m_pObj70) == 0x70, "CPredCompSub::m_pObj70");

struct CPredCompHolder {
    void* m_pReserved00;  // +0x00
    CPredCompSub* m_pSub; // +0x08
};

struct CPredEntityClassDesc {
    uint8_t m_OpaqueHead[0x58];    // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque entity class descriptor prefix
    uint16_t* m_pComponentOffsets; // +0x58
};

struct CPredEntityIdentity {
    uint8_t* m_pComponentData;       // +0x00
    CPredEntityClassDesc* m_pClass;  // +0x08
};

class CPredLocalPlayer {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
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
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149();
    virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154();
    virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164();
    virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169();
    virtual void v170(); virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174();
    virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183(); virtual void v184();
    virtual void v185(); virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189();
    virtual void v190(); virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194();
    virtual void v195(); virtual void v196(); virtual void v197(); virtual void v198(); virtual void v199();
    virtual void v200(); virtual void v201(); virtual void v202(); virtual void v203(); virtual void v204();
    virtual void v205(); virtual void v206(); virtual void v207(); virtual void v208(); virtual void v209();
    virtual void v210(); virtual void v211(); virtual void v212(); virtual void v213(); virtual void v214();
    virtual void v215(); virtual void v216(); virtual void v217(); virtual void v218(); virtual void v219();
    virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223(); virtual void v224();
    virtual void v225(); virtual void v226(); virtual void v227(); virtual void v228(); virtual void v229();
    virtual void v230(); virtual void v231(); virtual void v232(); virtual void v233(); virtual void v234();
    virtual void v235(); virtual void v236(); virtual void v237(); virtual void v238(); virtual void v239();
    virtual void v240(); virtual void v241(); virtual void v242(); virtual void v243(); virtual void v244();
    virtual void v245(); virtual void v246(); virtual void v247(); virtual void v248(); virtual void v249();
    virtual void v250(); virtual void v251(); virtual void v252(); virtual void v253(); virtual void v254();
    virtual void v255(); virtual void v256(); virtual void v257(); virtual void v258(); virtual void v259();
    virtual void v260(); virtual void v261(); virtual void v262(); virtual void v263(); virtual void v264();
    virtual void v265(); virtual void v266(); virtual void v267(); virtual void v268(); virtual void v269();
    virtual void v270(); virtual void v271(); virtual void v272(); virtual void v273(); virtual void v274();
    virtual void v275(); virtual void v276(); virtual void v277(); virtual void v278(); virtual void v279();
    virtual void v280(); virtual void v281(); virtual void v282(); virtual void v283(); virtual void v284();
    virtual void v285(); virtual void v286(); virtual void v287(); virtual void v288(); virtual void v289();
    virtual void v290(); virtual void v291(); virtual void v292(); virtual void v293(); virtual void v294();
    virtual void v295(); virtual void v296(); virtual void v297(); virtual void v298(); virtual void v299();
    virtual void v300(); virtual void v301(); virtual void v302(); virtual void v303(); virtual void v304();
    virtual void v305(); virtual void v306(); virtual void v307(); virtual void v308(); virtual void v309();
    virtual void v310(); virtual void v311(); virtual void v312(); virtual void v313(); virtual void v314();
    virtual void v315(); virtual void v316(); virtual void v317(); virtual void v318(); virtual void v319();
    virtual void v320(); virtual void v321(); virtual void v322(); virtual void v323(); virtual void v324();
    virtual void v325(); virtual void v326(); virtual void v327(); virtual void v328(); virtual void v329();
    virtual void v330(); virtual void v331(); virtual void v332(); virtual void v333(); virtual void v334();
    virtual void v335(); virtual void v336(); virtual void v337(); virtual void v338(); virtual void v339();
    virtual void v340(); virtual void v341(); virtual void v342(); virtual void v343(); virtual void v344();
    virtual void v345(); virtual void v346(); virtual void v347(); virtual void v348(); virtual void v349();
    virtual void v350(); virtual void v351(); virtual void v352(); virtual void v353(); virtual void v354();
    virtual void v355(); virtual void v356(); virtual void v357(); virtual void v358(); virtual void v359();
    virtual void v360(); virtual void v361(); virtual void v362(); virtual void v363(); virtual void v364();
    virtual void v365(); virtual void v366(); virtual void v367(); virtual void v368(); virtual void v369();
    virtual void v370(); virtual void v371(); virtual void v372(); virtual void v373(); virtual void v374();
    virtual void v375(); virtual void v376(); virtual void v377(); virtual void v378(); virtual void v379();
    virtual void v380(); virtual void v381(); virtual void v382(); virtual void v383(); virtual void v384();
    virtual void v385(); virtual void v386(); virtual void v387(); virtual void v388(); virtual void v389();
    virtual void v390(); virtual void v391(); virtual void v392(); virtual void v393(); virtual void v394();
    virtual void v395(); virtual void v396(); virtual void v397(); virtual void v398(); virtual void v399();
    virtual void v400(); virtual void v401(); virtual void v402(); virtual void v403(); virtual void v404();
    virtual void v405(); virtual void v406(); virtual void v407(); virtual void v408();
    virtual void SetViewAngles(const void* pAngles); // slot 409 (+0xcc8)

    void* m_pReserved08;            // +0x008
    CPredEntityIdentity* m_pEntity; // +0x010
    uint8_t m_Opaque18[0x270];      // +0x018..+0x288 // RULE-EXCEPTION: filler-member, opaque C_BasePlayer fields before m_pSceneNode (+0x288)
    CPredSceneNode* m_pSceneNode;   // +0x288
};
static_assert(offsetof(CPredLocalPlayer, m_pEntity) == 0x10, "CPredLocalPlayer::m_pEntity");
static_assert(offsetof(CPredLocalPlayer, m_pSceneNode) == 0x288, "CPredLocalPlayer::m_pSceneNode");

extern CPredLocalPlayer* g_apPredPlayers[]; // src: client.dll:0x11622d8
extern int32_t g_nPredCompIndex;            // src: client.dll:0x10a9940

// src: RTTI .?AV?$CTier4AppSystem@VIPrediction@@$0A@@@ (client.dll:0x65f8c0, 0x086930)
template <class IInterface, int ConVarFlag = 0>
class CTier4AppSystem : public CTier3AppSystem<IInterface, ConVarFlag> {
public:
    void Disconnect() override;
    void Reconnect(CreateInterfaceFn factory, const char* pInterfaceName) override;
};

// The slots of the vtable client.dll:0xe8e738 behind those of IAppSystem; names of the public SDK iprediction.h where the body agrees.
class IPrediction : public IAppSystem {
public:
    virtual void Update(int nUnk1, int startframe);           // slot 11: client.dll:0x882110 ("CPrediction::Update")
    virtual void PreEntityPacketReceived(int nLastExecuted);  // slot 12: client.dll:0x87f5d0
    virtual void PostEntityPacketReceived();                  // slot 13: client.dll:0x87f630
    virtual void v14();                                       // client.dll:0x87f9d0
    virtual void PostNetworkDataReceived();                   // slot 15: client.dll:0x87fce0
    virtual void OnReceivedUncompressedPacket();              // slot 16: client.dll:0x87f5b0
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void RunCommand(class C_BasePlayer* player, struct CommandContextCmd_t* ucmd, class IMoveHelper* moveHelper); // slot 24, called at client.dll:0x7df9ff
};

// One split screen slot. src: public SDK CPrediction::Split_t (game/client/prediction.h of the 2023 branch) for the named members
struct PredictionSplit_t {
    int32_t m_nSplitSlot;                  // +0x00 its index, written by Init (client.dll:0x87eb60); -1 selects slot 0
    C_BasePlayer* m_pLocalPlayer;          // +0x08 client.dll:0x88220f guess: name
    int32_t m_nUnk10;                      // +0x10 no reader found
    int32_t m_nServerCommandsAcknowledged; // +0x14 PostNetworkDataReceived adds to it (client.dll:0x87fd78)
    bool m_bPreviousAckHadErrors;          // +0x18 PostNetworkDataReceived (client.dll:0x87fd7d, 0x87fdd9)
    bool m_bFirstTimePredicted;            // +0x19 client.dll:0x881f35; asked for with m_bInPrediction at 0x5e09e1
    PredictableList_t m_Predictables;      // +0x20 (public Source SDK g_Predictables)
};
static_assert(offsetof(PredictionSplit_t, m_nServerCommandsAcknowledged) == 0x14, "PredictionSplit_t::m_nServerCommandsAcknowledged");
static_assert(offsetof(PredictionSplit_t, m_bFirstTimePredicted) == 0x19, "PredictionSplit_t::m_bFirstTimePredicted");
static_assert(offsetof(PredictionSplit_t, m_Predictables) == 0x20, "PredictionSplit_t::m_Predictables");
static_assert(sizeof(PredictionSplit_t) == 0x48, "PredictionSplit_t size");

#pragma pack(push, 1)
struct PredictionDemoPacket_t { // guess: names; read at client.dll:0x883204 and 0x88320e
    uint32_t m_nHeader0;        // +0x00
    uint32_t m_nHeader4;        // +0x04
    uint32_t m_nHeader8;        // +0x08
    uint8_t m_nDemoFlag;        // +0x0c
    uint32_t m_nBigEndianCount; // +0x0d
};
#pragma pack(pop)
static_assert(offsetof(PredictionDemoPacket_t, m_nBigEndianCount) == 0x0d, "PredictionDemoPacket_t::m_nBigEndianCount offset");

class IVConCommDataReceived { // src: RTTI
public:
    virtual bool OnVConCommDataReceived(uint32_t nTag, uint16_t nVersion, int nSize, PredictionDemoPacket_t* pPacket) = 0;
};

struct CPredictionCopyState;

// The prediction object of the client (RTTI .?AVCPrediction@@). Members without "guess" have the name of the public SDK
// game/client/prediction.h (2023 branch), whose functions use them the same way.
class CPrediction : public CTier4AppSystem<IPrediction>, public IVConCommDataReceived {
public:
    CPrediction();
    ~CPrediction(); // not virtual: the vtable has no slot for it. src: client.dll:0x64e2c0

    int Init() override;                                          // src: client.dll:0x87eb00
    void Shutdown() override;                                     // src: client.dll:0x87ec00
    void PreEntityPacketReceived(int nLastExecuted) override;
    bool OnVConCommDataReceived(uint32_t nTag, uint16_t nVersion, int nSize, PredictionDemoPacket_t* pPacket) override; // src: client.dll:0x8831f0

    void SetLocalViewAngles(int32_t nSlot, const void* pAngles, const void* pVec);
    void RemovePredictable(C_BaseEntity* pEntity); // guess: name. src: client.dll:0x883270
    void CheckPredictConvar();                     // public SDK name. src: client.dll:0x87fac0
    void ReinitPredictables();                     // public SDK name. src: client.dll:0x87f3c0
    void ShutdownPredictables();                   // public SDK name, expanded in CheckPredictConvar

    int32_t m_nUnk30;                 // +0x30 the first argument of Update (client.dll:0x882128)
    bool m_bInPrediction;             // +0x34 set around the prediction of a slot (client.dll:0x88222d)
    bool m_bEnginePaused;             // +0x35 client.dll:0x882173
    int32_t m_nCommandsAcknowledged;  // +0x38 commands that the last packet acknowledged (client.dll:0x87f5f7) guess: name
    int32_t m_nLastExecutedCommand;   // +0x3c guess: name; str "preentitypacketrec:exec %d->%d [ack %d]" (client.dll:0x87f617)
    int32_t m_nPreviousStartFrame;    // +0x40 client.dll:0x88218d; -1 when "cl_predict" changes
    int32_t m_nUnk44;                 // +0x44 no reader found
    PredictionSplit_t m_Split[1];     // +0x48
    CGlobalVarsClient m_SavedVars;    // +0x90 copied from and to the global variables in Update (client.dll:0x88219e)
    bool m_bInReinit;                 // +0xc8 guess: name; set while the entities enter the lists (client.dll:0x87f3e0)
    bool m_bInShutdown;               // +0xc9 guess: name; set while the entities leave the lists (client.dll:0x87fbc0)
    bool m_bCLPredictValue;           // +0xca guess: name; the value of "cl_predict" (client.dll:0x87fadf)
    bool m_bOldCLPredictValue;        // +0xcb client.dll:0x87fae6
    bool m_bPredictionForcedOff;      // +0xcc guess: name; "cl_predict" reads as 0 while it is set (client.dll:0x87e7e6)
    uint8_t m_nDemoFlag;              // +0xcd guess: name; client.dll:0x883208
    bool m_bUnkCE;                    // +0xce cleared by the constructor
    void* m_pUnkD0;                   // +0xd0 cleared by the constructor
    int32_t m_nUnkD8;                 // +0xd8 cleared by the constructor
    CPredictionCopyState* m_pCopyState; // +0xe0 guess: name; made by Init, deleted by Shutdown (client.dll:0x87ebc7, 0x87ec18)
    int32_t m_nDemoCount;             // +0xe8 guess: name; client.dll:0x88321c
    int32_t m_nUnkEC;                 // +0xec -1 at the start
    int32_t m_nDemoPackets;           // +0xf0 guess: name; counted in PostNetworkDataReceived (client.dll:0x87fe0c)
    bool m_bDemoOverflow;             // +0xf4 guess: name; client.dll:0x883232, true at the start
    uint8_t m_OpaqueF5[0x18];         // +0xf5..+0x10d // RULE-EXCEPTION: filler-member, no reader found
    CUtlString m_strUnk110;           // +0x110 freed by the destructor (client.dll:0x64e2d9)
    void* m_pUnk118;                  // +0x118 no reader found
    CUtlVector<void*> m_vecUnk120;    // +0x120 freed by the destructor (client.dll:0x64e2cd) guess: the element type
};
static_assert(offsetof(CPrediction, m_nUnk30) == 0x30, "CPrediction::m_nUnk30 offset");
static_assert(offsetof(CPrediction, m_bEnginePaused) == 0x35, "CPrediction::m_bEnginePaused offset");
static_assert(offsetof(CPrediction, m_Split) == 0x48, "CPrediction::m_Split offset");
static_assert(offsetof(CPrediction, m_SavedVars) == 0x90, "CPrediction::m_SavedVars offset");
static_assert(offsetof(CPrediction, m_bInReinit) == 0xc8, "CPrediction::m_bInReinit offset");
static_assert(offsetof(CPrediction, m_pCopyState) == 0xe0, "CPrediction::m_pCopyState offset");
static_assert(offsetof(CPrediction, m_bDemoOverflow) == 0xf4, "CPrediction::m_bDemoOverflow offset");
static_assert(offsetof(CPrediction, m_strUnk110) == 0x110, "CPrediction::m_strUnk110 offset");
static_assert(offsetof(CPrediction, m_vecUnk120) == 0x120, "CPrediction::m_vecUnk120 offset");
extern CPrediction g_Prediction; // src: client.dll:0x10aead0

inline PredictableList_t& GetPredictables(int nSlot) { return g_Prediction.m_Split[nSlot].m_Predictables; }
