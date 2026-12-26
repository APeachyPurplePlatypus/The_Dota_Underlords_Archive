// src: RTTI (.?AVCBaseMultiplayerPlayer@@, .?AVCAI_Expresser@@, .?AVCMultiplayer_Expresser@@ in server.dll:0x7e9cd0, 263 B);
//      schema (work/schemas/server.dll.json: CAI_Expresser 0x68, CAI_ExpresserWithFollowup 0x78,
//              CMultiplayer_Expresser 0x80, CBaseMultiplayerPlayer 0x1548);
//      public Source SDK 2013 game/shared/multiplay_gamerules.h & basemultiplayerplayer.cpp (CBaseMultiplayerPlayer::CreateExpresser).

#include "source2/server_entities.h"
#include "source2/response_types.h"
#include "source2/tier1/utldict.h"

extern bool CaselessStringLessThan(const char* const& a, const char* const& b); // src: server.dll:0x209ba0
extern int32_t g_nExpresserCount;                                               // src: server.dll:0x1289c18; guess: name

class CAI_Expresser;
class CAI_ExpresserSink {
public:
    virtual void OnSpokeConcept(const char* pszConcept, void* pResponse);
    virtual void OnStartSpeaking();
    virtual bool UseSemaphore();
    virtual void ExpresserSinkSlot3();
};
static_assert(sizeof(CAI_ExpresserSink) == 0x08, "CAI_ExpresserSink size");

class CResponseQueue {
public:
    void AddExpresserHost(CAI_Expresser* pHost); // src: server.dll:0x7b1530
};

class CResponseQueueManager : public CBaseGameSystem {
public:
    CResponseQueue* GetQueue() { return m_pQueue; }

    CResponseQueue* m_pQueue; // +0x18
};
static_assert(offsetof(CResponseQueueManager, m_pQueue) == 0x18, "CResponseQueueManager::m_pQueue");
extern CResponseQueueManager g_ResponseQueueManager; // src: server.dll:0x11f8340

struct ConceptHistory_t {
    float timeSpoken;        // +0x00
    CRR_Response m_response; // +0x08
};
static_assert(sizeof(ConceptHistory_t) == 0x1f8, "ConceptHistory_t size");

// src: server.dll:0x7e9d05 & 0x44e438; both CAI_ExpresserWithFollowup and CMultiplayer_Expresser increment 0x1289c18
//      immediately before storing ??_7CAI_Expresser@@6B@ (base subobject constructor; guess: name).
class CAI_ExpresserCounter {
public:
    CAI_ExpresserCounter() { ++g_nExpresserCount; }
};

class CConceptHistoryDict {
public:
    CConceptHistoryDict() : m_Elements() {
        m_Elements.SetLessFunc(CaselessStringLessThan);
    }

    CUtlMap<const char*, ConceptHistory_t, int> m_Elements;
};

class CAI_Expresser : public CAI_ExpresserCounter {
public:
    CAI_Expresser(CBaseFlex* pOuter = nullptr)
        : m_pSink(nullptr),
          m_ConceptHistories() {
        m_flStopTalkTime = 0.0f;
        m_flStopTalkTimeWithoutDelay = 0.0f;
        m_flBlockedTalkTime = 0.0f;
        m_voicePitch = 100;
        m_flLastTimeAcceptedSpeak = 0.0f;
        m_bAllowSpeakingInterrupts = false;
        m_bConsiderSceneInvolvementAsSpeech = false;
        m_nLastSpokenPriority = 0;
        m_pOuter = pOuter;
        if (pOuter) {
            CResponseQueue* pQueue = g_ResponseQueueManager.GetQueue();
            if (pQueue) {
                pQueue->AddExpresserHost(this);
            }
        }
    }

    virtual bool Speak();
    virtual CSchemaClassBinding* Schema_DynamicBinding();
    virtual bool SpeakDispatchResponse();
    virtual void ExpresserSlot3();
    virtual void OnSpeechFinished();

    void Connect(CAI_ExpresserSink* pSink) { m_pSink = pSink; }

    CAI_ExpresserSink* m_pSink;             // +0x08
    CConceptHistoryDict m_ConceptHistories; // +0x10
    float m_flStopTalkTime;                 // +0x40
    float m_flStopTalkTimeWithoutDelay;     // +0x44
    float m_flBlockedTalkTime;              // +0x48
    int m_voicePitch;                       // +0x4c
    float m_flLastTimeAcceptedSpeak;        // +0x50
    bool m_bAllowSpeakingInterrupts;        // +0x54
    bool m_bConsiderSceneInvolvementAsSpeech; // +0x55
    int m_nLastSpokenPriority;              // +0x58
    CBaseFlex* m_pOuter;                    // +0x60
};
static_assert(offsetof(CAI_Expresser, m_pOuter) == 0x60, "CAI_Expresser::m_pOuter");
static_assert(sizeof(CAI_Expresser) == 0x68, "CAI_Expresser size");

class CAI_ExpresserWithFollowup : public CAI_Expresser {
public:
    CAI_ExpresserWithFollowup(CBaseFlex* pOuter = nullptr)
        : CAI_Expresser(pOuter),
          m_pPostponedFollowup(nullptr),
          m_nSpeechFilter(3),
          m_nLastFollowupIndex(-1) {}

    void* m_pPostponedFollowup;   // +0x68
    int32_t m_nSpeechFilter;      // +0x70 guess: name
    int32_t m_nLastFollowupIndex; // +0x74 guess: name
};
static_assert(sizeof(CAI_ExpresserWithFollowup) == 0x78, "CAI_ExpresserWithFollowup size");

class CMultiplayer_Expresser : public CAI_ExpresserWithFollowup {
public:
    CMultiplayer_Expresser(CBaseFlex* pOuter = nullptr)
        : CAI_ExpresserWithFollowup(pOuter),
          m_bAllowMultipleScenes(false) {}

    bool m_bAllowMultipleScenes; // +0x78
    uint8_t m_bAllowMultipleScenesAlign[7];
};
static_assert(offsetof(CMultiplayer_Expresser, m_bAllowMultipleScenes) == 0x78, "CMultiplayer_Expresser::m_bAllowMultipleScenes");
static_assert(sizeof(CMultiplayer_Expresser) == 0x80, "CMultiplayer_Expresser size");

class CBaseMultiplayerPlayer : public CBasePlayer, public CAI_ExpresserSink {
public:
    CMultiplayer_Expresser* CreateExpresser(); // server.dll:0x7e9cd0 (263 B)

    int32_t m_iIgnoreGlobalChat;            // +0x1518
    float m_flAreaCaptureScoreAccumulator;  // +0x151c
    float m_flCapPointScoreRate;            // +0x1520
    int32_t m_iCurrentConcept;              // +0x1524
    CMultiplayer_Expresser* m_pExpresser;   // +0x1528
    float m_flConnectionTime;               // +0x1530
    float m_flLastForcedChangeTeamTime;     // +0x1534
    int64_t m_iBalanceScore;                // +0x1538
    void* m_pAchievementKV;                 // +0x1540
};
static_assert(offsetof(CBaseMultiplayerPlayer, m_pExpresser) == 0x1528, "CBaseMultiplayerPlayer::m_pExpresser");
static_assert(sizeof(CBaseMultiplayerPlayer) == 0x1548, "CBaseMultiplayerPlayer size");

// server.dll:0x7e9cd0 (263 B)
CMultiplayer_Expresser* CBaseMultiplayerPlayer::CreateExpresser() {
    m_pExpresser = new CMultiplayer_Expresser(this);
    if (!m_pExpresser) {
        return nullptr;
    }
    m_pExpresser->Connect(this);
    return m_pExpresser;
}
