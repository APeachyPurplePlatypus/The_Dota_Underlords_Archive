// client.dll: atexit destructors of the static CGameMsg_k_EMsg* handler objects (FUN_c71180 .. FUN_c78350).
// Same statics as 0x00a2d0_GameMsgHandler_instances.cpp, but here ~CGameMessageHandler unregisters the handler
// (FUN_6bf530 remove on the registry from FUN_6be050), which is what the compiler-generated '`dynamic atexit destructor'
// stubs inline before restoring the interface vptr.
// client.dll: static message-handler objects. Each class derives from panorama-independent CGameMessageHandler<id, message>,
// whose constructor registers the handler with the message registry (FUN_6bf3c0(FUN_6be050(), id, this)).
// src: RTTI CGameMsg_k_EMsg*, CGameMessageHandler, IGameMessageBufferHandler
struct CGameMessageRegistry;
extern CGameMessageRegistry* FUN_6be050(); // src: FUN_6be050
extern void FUN_6bf3c0(CGameMessageRegistry* pRegistry, int nMsgId, void* pHandler); // src: FUN_6bf3c0
extern void FUN_6bf530(CGameMessageRegistry* pRegistry, int nMsgId, void* pHandler); // src: FUN_6bf530
class IGameMessageBufferHandler { public: virtual ~IGameMessageBufferHandler() {} };
template <int kMsgId, class TMsg> class CGameMessageHandler : public IGameMessageBufferHandler {
public:
    CGameMessageHandler() { FUN_6bf3c0(FUN_6be050(), kMsgId, this); }
    virtual ~CGameMessageHandler() { FUN_6bf530(FUN_6be050(), kMsgId, this); }
};
class CMsgClientConnectionComplete;
class CMsgClientConnectionStarted;
class CMsgIndividualPostMatchStats;
class CMsgItemChangedOwner;
class CMsgNetBufferContents;
class CMsgNetBufferRemoved;
class CMsgPlayerAcquiredItem;
class CMsgPlayerChallengeCompletePrediction;
class CMsgPlayerCombatResult;
class CMsgPlayerCombinedHero;
class CMsgPlayerEliminated;
class CMsgPlayerLevelUp;
class CMsgPlayerOrderProcessed;
class CMsgPlayerRecievedUnitFromDuosPartner;
class CMsgPlayerSelectedTalent;
class CMsgPlayerStateUpdatesComplete;
class CMsgPlayerWinStreak;
class CMsgRecordLocalBotStats;
class CMsgServerToClientChatMsg;
class CMsgServerToClientClickMsg;
class CMsgServerToClientNotificationChanged;
class CMsgServerToClientTeammateDuosMessage;
// src: RTTI CGameMsg_k_EMsgClientConnectionComplete, FUN_00a2d0
class CGameMsg_k_EMsgClientConnectionComplete : public CGameMessageHandler<4, CMsgClientConnectionComplete> { public: virtual ~CGameMsg_k_EMsgClientConnectionComplete() {} };
static CGameMsg_k_EMsgClientConnectionComplete g_CGameMsg_k_EMsgClientConnectionComplete_10a88b0;
// src: RTTI CGameMsg_k_EMsgPlayerOrderProcessed, FUN_0352f0
class CGameMsg_k_EMsgPlayerOrderProcessed : public CGameMessageHandler<16, CMsgPlayerOrderProcessed> { public: virtual ~CGameMsg_k_EMsgPlayerOrderProcessed() {} };
static CGameMsg_k_EMsgPlayerOrderProcessed g_CGameMsg_k_EMsgPlayerOrderProcessed_10aec08;
// src: RTTI CGameMsg_k_EMsgClientConnectionStarted, FUN_035ce0
class CGameMsg_k_EMsgClientConnectionStarted : public CGameMessageHandler<3, CMsgClientConnectionStarted> { public: virtual ~CGameMsg_k_EMsgClientConnectionStarted() {} };
static CGameMsg_k_EMsgClientConnectionStarted g_CGameMsg_k_EMsgClientConnectionStarted_10aecf8;
// src: RTTI CGameMsg_k_EMsgPlayerRecievedUnitFromDuosPartner, FUN_035d20
class CGameMsg_k_EMsgPlayerRecievedUnitFromDuosPartner : public CGameMessageHandler<30, CMsgPlayerRecievedUnitFromDuosPartner> { public: virtual ~CGameMsg_k_EMsgPlayerRecievedUnitFromDuosPartner() {} };
static CGameMsg_k_EMsgPlayerRecievedUnitFromDuosPartner g_CGameMsg_k_EMsgPlayerRecievedUnitFromDuosPartner_10aed00;
// src: RTTI CGameMsg_k_EMsgRecordLocalBotStats, FUN_035d60
class CGameMsg_k_EMsgRecordLocalBotStats : public CGameMessageHandler<15, CMsgRecordLocalBotStats> { public: virtual ~CGameMsg_k_EMsgRecordLocalBotStats() {} };
static CGameMsg_k_EMsgRecordLocalBotStats g_CGameMsg_k_EMsgRecordLocalBotStats_10aed08;
// src: RTTI CGameMsg_k_eMsgIndividualPostMatchStats, FUN_035da0
class CGameMsg_k_eMsgIndividualPostMatchStats : public CGameMessageHandler<24, CMsgIndividualPostMatchStats> { public: virtual ~CGameMsg_k_eMsgIndividualPostMatchStats() {} };
static CGameMsg_k_eMsgIndividualPostMatchStats g_CGameMsg_k_eMsgIndividualPostMatchStats_10aed10;
// src: RTTI CGameMsg_k_EMsgPlayerStateUpdatesComplete, FUN_035de0
class CGameMsg_k_EMsgPlayerStateUpdatesComplete : public CGameMessageHandler<26, CMsgPlayerStateUpdatesComplete> { public: virtual ~CGameMsg_k_EMsgPlayerStateUpdatesComplete() {} };
static CGameMsg_k_EMsgPlayerStateUpdatesComplete g_CGameMsg_k_EMsgPlayerStateUpdatesComplete_10aed18;
// src: RTTI CGameMsg_k_EMsgPlayerChallengeCompletePrediction, FUN_036720
class CGameMsg_k_EMsgPlayerChallengeCompletePrediction : public CGameMessageHandler<38, CMsgPlayerChallengeCompletePrediction> { public: virtual ~CGameMsg_k_EMsgPlayerChallengeCompletePrediction() {} };
static CGameMsg_k_EMsgPlayerChallengeCompletePrediction g_CGameMsg_k_EMsgPlayerChallengeCompletePrediction_10aed20;
// src: RTTI CGameMsg_k_EMsgNetBufferContents, FUN_0388b0
class CGameMsg_k_EMsgNetBufferContents : public CGameMessageHandler<2, CMsgNetBufferContents> { public: virtual ~CGameMsg_k_EMsgNetBufferContents() {} };
static CGameMsg_k_EMsgNetBufferContents g_CGameMsg_k_EMsgNetBufferContents_10af198;
// src: RTTI CGameMsg_k_EMsgNetBufferRemoved, FUN_0388f0
class CGameMsg_k_EMsgNetBufferRemoved : public CGameMessageHandler<11, CMsgNetBufferRemoved> { public: virtual ~CGameMsg_k_EMsgNetBufferRemoved() {} };
static CGameMsg_k_EMsgNetBufferRemoved g_CGameMsg_k_EMsgNetBufferRemoved_10af1a0;
// src: RTTI CGameMsg_k_EMsgPlayerCombinedHero, FUN_038930
class CGameMsg_k_EMsgPlayerCombinedHero : public CGameMessageHandler<8, CMsgPlayerCombinedHero> { public: virtual ~CGameMsg_k_EMsgPlayerCombinedHero() {} };
static CGameMsg_k_EMsgPlayerCombinedHero g_CGameMsg_k_EMsgPlayerCombinedHero_10af1a8;
// src: RTTI CGameMsg_k_EMsgPlayerCombatResult, FUN_038970
class CGameMsg_k_EMsgPlayerCombatResult : public CGameMessageHandler<9, CMsgPlayerCombatResult> { public: virtual ~CGameMsg_k_EMsgPlayerCombatResult() {} };
static CGameMsg_k_EMsgPlayerCombatResult g_CGameMsg_k_EMsgPlayerCombatResult_10af1b0;
// src: RTTI CGameMsg_k_EMsgPlayerWinStreak, FUN_0389b0
class CGameMsg_k_EMsgPlayerWinStreak : public CGameMessageHandler<10, CMsgPlayerWinStreak> { public: virtual ~CGameMsg_k_EMsgPlayerWinStreak() {} };
static CGameMsg_k_EMsgPlayerWinStreak g_CGameMsg_k_EMsgPlayerWinStreak_10af1b8;
// src: RTTI CGameMsg_k_EMsgPlayerLevelUp, FUN_0389f0
class CGameMsg_k_EMsgPlayerLevelUp : public CGameMessageHandler<19, CMsgPlayerLevelUp> { public: virtual ~CGameMsg_k_EMsgPlayerLevelUp() {} };
static CGameMsg_k_EMsgPlayerLevelUp g_CGameMsg_k_EMsgPlayerLevelUp_10af1c0;
// src: RTTI CGameMsg_k_EMsgItemChangedOwner, FUN_038a30
class CGameMsg_k_EMsgItemChangedOwner : public CGameMessageHandler<22, CMsgItemChangedOwner> { public: virtual ~CGameMsg_k_EMsgItemChangedOwner() {} };
static CGameMsg_k_EMsgItemChangedOwner g_CGameMsg_k_EMsgItemChangedOwner_10af1c8;
// src: RTTI CGameMsg_k_EMsgPlayerAcquiredItem, FUN_038a70
class CGameMsg_k_EMsgPlayerAcquiredItem : public CGameMessageHandler<18, CMsgPlayerAcquiredItem> { public: virtual ~CGameMsg_k_EMsgPlayerAcquiredItem() {} };
static CGameMsg_k_EMsgPlayerAcquiredItem g_CGameMsg_k_EMsgPlayerAcquiredItem_10af1d0;
// src: RTTI CGameMsg_k_EMsgPlayerSelectedTalent, FUN_038ab0
class CGameMsg_k_EMsgPlayerSelectedTalent : public CGameMessageHandler<29, CMsgPlayerSelectedTalent> { public: virtual ~CGameMsg_k_EMsgPlayerSelectedTalent() {} };
static CGameMsg_k_EMsgPlayerSelectedTalent g_CGameMsg_k_EMsgPlayerSelectedTalent_10af1d8;
// src: RTTI CGameMsg_k_EMsgPlayerEliminated, FUN_038af0
class CGameMsg_k_EMsgPlayerEliminated : public CGameMessageHandler<14, CMsgPlayerEliminated> { public: virtual ~CGameMsg_k_EMsgPlayerEliminated() {} };
static CGameMsg_k_EMsgPlayerEliminated g_CGameMsg_k_EMsgPlayerEliminated_10af1e0;
// src: RTTI CGameMsg_k_EMsgServerToClientChatMsg, FUN_038b30
class CGameMsg_k_EMsgServerToClientChatMsg : public CGameMessageHandler<13, CMsgServerToClientChatMsg> { public: virtual ~CGameMsg_k_EMsgServerToClientChatMsg() {} };
static CGameMsg_k_EMsgServerToClientChatMsg g_CGameMsg_k_EMsgServerToClientChatMsg_10af1e8;
// src: RTTI CGameMsg_k_EMsgServerToClientClickMsg, FUN_038b70
class CGameMsg_k_EMsgServerToClientClickMsg : public CGameMessageHandler<37, CMsgServerToClientClickMsg> { public: virtual ~CGameMsg_k_EMsgServerToClientClickMsg() {} };
static CGameMsg_k_EMsgServerToClientClickMsg g_CGameMsg_k_EMsgServerToClientClickMsg_10af1f0;
// src: RTTI CGameMsg_k_EMsgServerToClientTeammateDuosMessage, FUN_038bb0
class CGameMsg_k_EMsgServerToClientTeammateDuosMessage : public CGameMessageHandler<28, CMsgServerToClientTeammateDuosMessage> { public: virtual ~CGameMsg_k_EMsgServerToClientTeammateDuosMessage() {} };
static CGameMsg_k_EMsgServerToClientTeammateDuosMessage g_CGameMsg_k_EMsgServerToClientTeammateDuosMessage_10af1f8;
// src: RTTI CGameMsg_k_EMsgServerToClientNotificationChanged, FUN_038bf0
class CGameMsg_k_EMsgServerToClientNotificationChanged : public CGameMessageHandler<21, CMsgServerToClientNotificationChanged> { public: virtual ~CGameMsg_k_EMsgServerToClientNotificationChanged() {} };
static CGameMsg_k_EMsgServerToClientNotificationChanged g_CGameMsg_k_EMsgServerToClientNotificationChanged_10af200;
