#pragma once
// src: RTTI (.?AVCBaseMultiplayerPlayer@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CBaseMultiplayerPlayer 0x1548 [9 fields], base CBasePlayer 0x1510);
//      reads server_entities.h read-only.
// Standalone Source 2 server CBaseMultiplayerPlayer header.

#include <stddef.h>
#include <stdint.h>

#include "ai_speech.h"
#include "server_entities.h"
#include "server_flex_expresser.h"

struct CMultiplayerConceptSymbol {
    CMultiplayerConceptSymbol(const char* pszConcept); // src: server.dll:0xbd6f20
    CMultiplayerConceptSymbol(const CMultiplayerConceptSymbol& other) : m_nSymbol(other.m_nSymbol) {}

    uint16_t m_nSymbol; // +0x00
};

struct CMultiplayerConcept {
    CMultiplayerConcept(const char* pszConcept)
        : m_Symbol(pszConcept), m_nHandle(-1) {}
    CMultiplayerConcept(const CMultiplayerConcept& other)
        : m_Symbol(other.m_Symbol), m_nHandle(other.m_nHandle) {}

    CMultiplayerConceptSymbol m_Symbol; // +0x00
    uint16_t m_nAlign;                  // +0x02
    int32_t m_nHandle;                  // +0x04
};
static_assert(sizeof(CMultiplayerConcept) == 0x08, "CMultiplayerConcept size");

class IMultiplayerGameRules {
public:
    virtual void Mgr0(); virtual void Mgr1(); virtual void Mgr2(); virtual void Mgr3();
    virtual void Mgr4(); virtual void Mgr5(); virtual void Mgr6(); virtual void Mgr7();
    virtual void Mgr8(); virtual void Mgr9(); virtual void Mgr10(); virtual void Mgr11();
    virtual void Mgr12(); virtual void Mgr13(); virtual void Mgr14(); virtual void Mgr15();
    virtual void Mgr16(); virtual void Mgr17(); virtual void Mgr18(); virtual void Mgr19();
    virtual void Mgr20(); virtual void Mgr21(); virtual void Mgr22(); virtual void Mgr23();
    virtual void Mgr24(); virtual void Mgr25(); virtual void Mgr26(); virtual void Mgr27();
    virtual void Mgr28(); virtual void Mgr29(); virtual void Mgr30(); virtual void Mgr31();
    virtual void Mgr32(); virtual void Mgr33(); virtual void Mgr34(); virtual void Mgr35();
    virtual void Mgr36(); virtual void Mgr37(); virtual void Mgr38(); virtual void Mgr39();
    virtual void Mgr40(); virtual void Mgr41(); virtual void Mgr42(); virtual void Mgr43();
    virtual void Mgr44(); virtual void Mgr45(); virtual void Mgr46(); virtual void Mgr47();
    virtual void Mgr48(); virtual void Mgr49(); virtual void Mgr50(); virtual void Mgr51();
    virtual void Mgr52(); virtual void Mgr53(); virtual void Mgr54(); virtual void Mgr55();
    virtual void Mgr56(); virtual void Mgr57(); virtual void Mgr58(); virtual void Mgr59();
    virtual void Mgr60(); virtual void Mgr61(); virtual void Mgr62(); virtual void Mgr63();
    virtual void Mgr64(); virtual void Mgr65(); virtual void Mgr66(); virtual void Mgr67();
    virtual void Mgr68(); virtual void Mgr69(); virtual void Mgr70(); virtual void Mgr71();
    virtual void Mgr72(); virtual void Mgr73(); virtual void Mgr74(); virtual void Mgr75();
    virtual void Mgr76(); virtual void Mgr77(); virtual void Mgr78(); virtual void Mgr79();
    virtual void Mgr80(); virtual void Mgr81(); virtual void Mgr82(); virtual void Mgr83();
    virtual void Mgr84(); virtual void Mgr85(); virtual void Mgr86(); virtual void Mgr87();
    virtual void Mgr88(); virtual void Mgr89(); virtual void Mgr90(); virtual void Mgr91();
    virtual void Mgr92(); virtual void Mgr93(); virtual void Mgr94(); virtual void Mgr95();
    virtual void Mgr96(); virtual void Mgr97(); virtual void Mgr98(); virtual void Mgr99();
    virtual void Mgr100(); virtual void Mgr101(); virtual void Mgr102(); virtual void Mgr103();
    virtual void Mgr104(); virtual void Mgr105(); virtual void Mgr106(); virtual void Mgr107();
    virtual void Mgr108(); virtual void Mgr109(); virtual void Mgr110(); virtual void Mgr111();
    virtual void Mgr112(); virtual void Mgr113();
    virtual int32_t PlayerRelationship(CBaseEntity* pPlayer, CBaseEntity* pTarget); // slot 114 (+0x390)
};

class IMultiplayerAchievementMgr {
public:
    virtual void Am0(); virtual void Am1(); virtual void Am2(); virtual void Am3();
    virtual void Am4(); virtual void Am5(); virtual void Am6(); virtual void Am7();
    virtual void Am8(); virtual void Am9(); virtual void Am10(); virtual void Am11();
    virtual void Am12(); virtual void Am13(); virtual void Am14(); virtual void Am15();
    virtual void Am16();
    virtual void OnPlayerSpawned(CBaseEntity* pPlayer); // slot 17 (+0x88)
};

class IMultiplayerEngineServer {
public:
    virtual void Me0(); virtual void Me1(); virtual void Me2(); virtual void Me3();
    virtual void Me4(); virtual void Me5(); virtual void Me6(); virtual void Me7();
    virtual void Me8(); virtual void Me9(); virtual void Me10(); virtual void Me11();
    virtual void Me12(); virtual void Me13(); virtual void Me14(); virtual void Me15();
    virtual void Me16(); virtual void Me17(); virtual void Me18(); virtual void Me19();
    virtual void Me20(); virtual void Me21(); virtual void Me22(); virtual void Me23();
    virtual void Me24(); virtual void Me25(); virtual void Me26(); virtual void Me27();
    virtual void Me28(); virtual void Me29(); virtual void Me30(); virtual void Me31();
    virtual void Me32(); virtual void Me33(); virtual void Me34(); virtual void Me35();
    virtual void Me36(); virtual void Me37(); virtual void Me38(); virtual void Me39();
    virtual void Me40(); virtual void Me41(); virtual void Me42(); virtual void Me43();
    virtual void Me44(); virtual void Me45(); virtual void Me46(); virtual void Me47();
    virtual void Me48(); virtual void Me49(); virtual void Me50(); virtual void Me51();
    virtual void Me52(); virtual void Me53(); virtual void Me54(); virtual void Me55();
    virtual void Me56(); virtual void Me57(); virtual void Me58(); virtual void Me59();
    virtual void Me60(); virtual void Me61(); virtual void Me62(); virtual void Me63();
    virtual void Me64(); virtual void Me65(); virtual void Me66(); virtual void Me67();
    virtual void Me68(); virtual void Me69(); virtual void Me70(); virtual void Me71();
    virtual void Me72(); virtual void Me73(); virtual void Me74(); virtual void Me75();
    virtual void Me76(); virtual void Me77(); virtual void Me78(); virtual void Me79();
    virtual void Me80();
    virtual IMultiplayerAchievementMgr* GetAchievementMgr(); // slot 81 (+0x288)
};

// CAI_ExpresserSink (server_flex_expresser.h) is the second base of CBaseMultiplayerPlayer, at +0x1510.

// public Source SDK ai_speech.h: an expresser with followups
// schema: CAI_ExpresserWithFollowup 0x78, CMultiplayer_Expresser 0x80
class CAI_ExpresserWithFollowup : public CAI_Expresser {
public:
    void* m_pPostponedFollowup;   // +0x68
    int32_t m_nSpeechFilter;      // +0x70 guess: name
    int32_t m_nLastFollowupIndex; // +0x74 guess: name
};
static_assert(sizeof(CAI_ExpresserWithFollowup) == 0x78, "CAI_ExpresserWithFollowup size");

struct CMultiplayerExpresser : public CAI_ExpresserWithFollowup {
    bool FindResponse(CMultiplayerConcept concept, const char* pszModifiers, bool bFlag, void* pOut, void* pFilter); // src: server.dll:0x7b0630
    bool SpeakConceptInternal(const CMultiplayerConcept& concept, const char* pszModifiers, void* pOutResponse, void* pFilter, void* pRecipient); // src: server.dll:0x7b02f0; guess: name and const-ref concept (tail-called by CBaseMultiplayerPlayer::SpeakConceptInternal slot 573 with the same arguments, concept passed through in rdx)

    bool m_bAllowMultipleScenes; // +0x78
};

extern IMultiplayerGameRules* g_pMpGameRules;         // src: server.dll:0x12b5fc0
extern IMultiplayerEngineServer* g_pMpEngine;         // src: server.dll:0x12b5fb8
extern const char* g_pszMpConceptNames[];             // src: server.dll:0xf52930

void Server_MpBaseSpawn(CBasePlayer* pSelf, void* pKV); // src: server.dll:0x8e9220

// ---- CBaseMultiplayerPlayer (schema server.dll.json: sizeof 0x1548, 9 fields, base CBasePlayer 0x1510) ----
class CBaseMultiplayerPlayer : public CBasePlayer, public CAI_ExpresserSink {
public:
    CBaseMultiplayerPlayer();
    ~CBaseMultiplayerPlayer() override;
    CMultiplayerExpresser* GetExpresser() override; // slot 549 (+0x1128) server.dll:0x7e9b60
    virtual void MpSlot568(); virtual void MpSlot569();
    virtual void MpSlot570(); virtual void MpSlot571(); virtual void MpSlot572();
    virtual bool SpeakConceptInternal(CMultiplayerConcept concept, const char* pszModifiers, void* pOutResponse, void* pFilter, void* pRecipient); // slot 573 (+0x11e8)
    virtual void MpSlot574(); virtual void MpSlot575(); virtual void MpSlot576(); virtual void MpSlot577();
    virtual bool SpeakConceptIfAllowed(CMultiplayerConcept concept, int32_t bCheckAlive, const char* pszModifiers, void* pOutResponse, void* pFilter, void* pRecipient); // slot 578 (+0x1210 -> 0x7e9e50)
    virtual void MpSlot579(); virtual void MpSlot580(); virtual void MpSlot581(); virtual void MpSlot582();
    virtual void OnAchievementEarned(int iAchievement); // slot 583 (+0x1238): called at server.dll:0x89be30; public Source SDK basemultiplayerplayer.h

    bool SpeakConceptIfAllowedImpl(CMultiplayerConcept concept, int32_t bUnused, const char* pszModifiers, void* pOutResponse, void* pFilter, void* pRecipient); // server.dll:0x7e9e50 (130 B)
    bool SpeakConceptByIndex(int32_t iConcept, const char* pszModifiers, void* pOutResponse, void* pFilter, void* pRecipient); // server.dll:0x7e9ee0 (130 B)
    bool CanHearAndReadChatFrom(CBasePlayer* pPlayer);                                         // server.dll:0x7e9f70 (80 B)
    int32_t CalculateTeamBalanceScore();                                                       // server.dll:0x7ea070 (203 B)
    void SpawnWithKV(void* pKV);                                                               // server.dll:0x7ea140 (103 B)
    bool FindResponseForConcept(CMultiplayerConcept concept, const char* pszModifiers, bool bFlag, void* pOut, void* pFilter); // server.dll:0x813d90 (92 B)
    bool SpeakConceptByName(const char* pszConcept);                                           // server.dll:0x813df0 (68 B)

    int32_t m_iIgnoreGlobalChat;            // +0x1518
    float m_flAreaCaptureScoreAccumulator;  // +0x151c
    float m_flCapPointScoreRate;            // +0x1520
    int32_t m_iCurrentConcept;              // +0x1524
    CMultiplayerExpresser* m_pExpresser;    // +0x1528
    float m_flConnectionTime;               // +0x1530
    float m_flLastForcedChangeTeamTime;     // +0x1534
    int32_t m_iBalanceScore;                // +0x1538
    KeyValues* m_pAchievementKV; // +0x1540
};
static_assert(offsetof(CBaseMultiplayerPlayer, m_iIgnoreGlobalChat) == 0x1518, "m_iIgnoreGlobalChat");
static_assert(offsetof(CBaseMultiplayerPlayer, m_iCurrentConcept) == 0x1524, "m_iCurrentConcept");
static_assert(offsetof(CBaseMultiplayerPlayer, m_pExpresser) == 0x1528, "m_pExpresser");
static_assert(offsetof(CBaseMultiplayerPlayer, m_flConnectionTime) == 0x1530, "m_flConnectionTime");
static_assert(offsetof(CBaseMultiplayerPlayer, m_pAchievementKV) == 0x1540, "m_pAchievementKV");
static_assert(sizeof(CBaseMultiplayerPlayer) == 0x1548, "CBaseMultiplayerPlayer size");
