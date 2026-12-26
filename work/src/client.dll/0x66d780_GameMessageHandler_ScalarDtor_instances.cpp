// client.dll: scalar deleting destructors of the CGameMessageHandler<id, message> instances: the destructor removes the
// handler from the message registry (FUN_6bf530(FUN_6be050(), id, this)), then the interface vptr is restored.
// src: RTTI CGameMessageHandler, IGameMessageBufferHandler; FUN_6be050 (registry), FUN_6bf3c0 (add), FUN_6bf530 (remove)
#include <stddef.h>
void operator delete(void*, size_t);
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
class CMsgIndividualPostMatchStats;
class CMsgItemChangedOwner;
class CMsgNetBufferRemoved;
class CMsgPlayerAcquiredItem;
class CMsgPlayerChallengeCompletePrediction;
class CMsgPlayerEliminated;
class CMsgPlayerLevelUp;
class CMsgPlayerRecievedUnitFromDuosPartner;
class CMsgPlayerSelectedTalent;
class CMsgPlayerStateUpdatesComplete;
class CMsgPlayerWinStreak;
class CMsgRecordLocalBotStats;
class CMsgServerToClientChatMsg;
class CMsgServerToClientClickMsg;
class CMsgServerToClientNotificationChanged;
class CMsgServerToClientTeammateDuosMessage;
template class CGameMessageHandler<30, CMsgPlayerRecievedUnitFromDuosPartner>; // FUN_66d780
template class CGameMessageHandler<15, CMsgRecordLocalBotStats>; // FUN_66d890
template class CGameMessageHandler<24, CMsgIndividualPostMatchStats>; // FUN_6703e0
template class CGameMessageHandler<26, CMsgPlayerStateUpdatesComplete>; // FUN_671cd0
template class CGameMessageHandler<38, CMsgPlayerChallengeCompletePrediction>; // FUN_679fa0
template class CGameMessageHandler<11, CMsgNetBufferRemoved>; // FUN_6c0e90
template class CGameMessageHandler<10, CMsgPlayerWinStreak>; // FUN_6c1140
template class CGameMessageHandler<19, CMsgPlayerLevelUp>; // FUN_6c1260
template class CGameMessageHandler<22, CMsgItemChangedOwner>; // FUN_6c1380
template class CGameMessageHandler<18, CMsgPlayerAcquiredItem>; // FUN_6c14b0
template class CGameMessageHandler<29, CMsgPlayerSelectedTalent>; // FUN_6c15d0
template class CGameMessageHandler<14, CMsgPlayerEliminated>; // FUN_6c16f0
template class CGameMessageHandler<13, CMsgServerToClientChatMsg>; // FUN_6c1830
template class CGameMessageHandler<37, CMsgServerToClientClickMsg>; // FUN_6c1900
template class CGameMessageHandler<28, CMsgServerToClientTeammateDuosMessage>; // FUN_6c19d0
template class CGameMessageHandler<21, CMsgServerToClientNotificationChanged>; // FUN_6c1b00
