// server.dll: static message-handler objects with their atexit destructors (??__F, FUN_c3a950..FUN_c3bae0; ~CServerMessageHandler unregisters via FUN_2ac7d0).
// server.dll: static message-handler objects. Each class derives from CServerMessageHandler<id, message>,
// whose constructor registers the handler with the message registry (FUN_2ac660(FUN_2a88d0(), id, this)).
// src: RTTI CGameMsg_k_EMsg*, {hk}Handler, {ik}BufferHandler
struct CGameMessageRegistry;
extern CGameMessageRegistry* FUN_2a88d0(); // src: FUN_2a88d0
extern void FUN_2ac660(CGameMessageRegistry* pRegistry, int nMsgId, void* pHandler); // src: FUN_2ac660
extern void FUN_2ac7d0(CGameMessageRegistry* pRegistry, int nMsgId, void* pHandler); // src: FUN_2ac7d0 (registry remove)
class IServerMessageBufferHandler { public: virtual ~IServerMessageBufferHandler() {} };
template <int kMsgId, class TMsg> class CServerMessageHandler : public IServerMessageBufferHandler {
public:
    CServerMessageHandler() { FUN_2ac660(FUN_2a88d0(), kMsgId, this); }
    virtual ~CServerMessageHandler() { FUN_2ac7d0(FUN_2a88d0(), kMsgId, this); }
};
class CMsgClientSetDebugNetBuffer;
class CMsgClientToServerChatMsg;
class CMsgClientToServerBoardBuddyCommand;
class CMsgClientToServerClickMsg;
class CMsgClientToServerLoadShareCode;
class CMsgClientToServerLocalPlayerInventory;
class CMsgClientToServerPuzzleLeaderboardCommand;
class CMsgClientToServerTeammateDuosMessage;
class CMsgClientToServerUpvoteNotification;
class CMsgPlayerMapPropCommand;
class CMsgPlayerOrder;
class CMsgPlayerPreferences;
// src: RTTI CGameMsg_k_EMsgClientToServerChatMsg, FUN_016070
class CGameMsg_k_EMsgClientToServerChatMsg : public CServerMessageHandler<12, CMsgClientToServerChatMsg> { public: virtual ~CGameMsg_k_EMsgClientToServerChatMsg() {} };
static CGameMsg_k_EMsgClientToServerChatMsg g_CGameMsg_k_EMsgClientToServerChatMsg_11ef320;
// src: RTTI CGameMsg_k_EMsgClientToServerTeammateDuosMessage, FUN_0160b0
class CGameMsg_k_EMsgClientToServerTeammateDuosMessage : public CServerMessageHandler<27, CMsgClientToServerTeammateDuosMessage> { public: virtual ~CGameMsg_k_EMsgClientToServerTeammateDuosMessage() {} };
static CGameMsg_k_EMsgClientToServerTeammateDuosMessage g_CGameMsg_k_EMsgClientToServerTeammateDuosMessage_11ef328;
// src: RTTI CGameMsg_k_EMsgPlayerOrder, FUN_0160f0
class CGameMsg_k_EMsgPlayerOrder : public CServerMessageHandler<6, CMsgPlayerOrder> { public: virtual ~CGameMsg_k_EMsgPlayerOrder() {} };
static CGameMsg_k_EMsgPlayerOrder g_CGameMsg_k_EMsgPlayerOrder_11ef330;
// src: RTTI CGameMsg_k_EMsgPlayerPreferences, FUN_016130
class CGameMsg_k_EMsgPlayerPreferences : public CServerMessageHandler<25, CMsgPlayerPreferences> { public: virtual ~CGameMsg_k_EMsgPlayerPreferences() {} };
static CGameMsg_k_EMsgPlayerPreferences g_CGameMsg_k_EMsgPlayerPreferences_11ef338;
// src: RTTI CGameMsg_k_EMsgClientToServerUpvoteNotification, FUN_0161c0
class CGameMsg_k_EMsgClientToServerUpvoteNotification : public CServerMessageHandler<20, CMsgClientToServerUpvoteNotification> { public: virtual ~CGameMsg_k_EMsgClientToServerUpvoteNotification() {} };
static CGameMsg_k_EMsgClientToServerUpvoteNotification g_CGameMsg_k_EMsgClientToServerUpvoteNotification_11ef388;
// src: RTTI CGameMsg_k_EMsgPlayerBoardBuddyCommand, FUN_016200
class CGameMsg_k_EMsgPlayerBoardBuddyCommand : public CServerMessageHandler<33, CMsgClientToServerBoardBuddyCommand> { public: virtual ~CGameMsg_k_EMsgPlayerBoardBuddyCommand() {} };
static CGameMsg_k_EMsgPlayerBoardBuddyCommand g_CGameMsg_k_EMsgPlayerBoardBuddyCommand_11ef390;
// src: RTTI CGameMsg_k_EMsgPlayerLoadPuzzleLeaderboardCommand, FUN_016240
class CGameMsg_k_EMsgPlayerLoadPuzzleLeaderboardCommand : public CServerMessageHandler<35, CMsgClientToServerPuzzleLeaderboardCommand> { public: virtual ~CGameMsg_k_EMsgPlayerLoadPuzzleLeaderboardCommand() {} };
static CGameMsg_k_EMsgPlayerLoadPuzzleLeaderboardCommand g_CGameMsg_k_EMsgPlayerLoadPuzzleLeaderboardCommand_11ef398;
// src: RTTI CGameMsg_k_EMsgPlayerMapPropCommand, FUN_016280
class CGameMsg_k_EMsgPlayerMapPropCommand : public CServerMessageHandler<34, CMsgPlayerMapPropCommand> { public: virtual ~CGameMsg_k_EMsgPlayerMapPropCommand() {} };
static CGameMsg_k_EMsgPlayerMapPropCommand g_CGameMsg_k_EMsgPlayerMapPropCommand_11ef3a0;
// src: RTTI CGameMsg_k_EMsgClientToServerClickMsg, FUN_0162c0
class CGameMsg_k_EMsgClientToServerClickMsg : public CServerMessageHandler<36, CMsgClientToServerClickMsg> { public: virtual ~CGameMsg_k_EMsgClientToServerClickMsg() {} };
static CGameMsg_k_EMsgClientToServerClickMsg g_CGameMsg_k_EMsgClientToServerClickMsg_11ef3a8;
// src: RTTI CGameMsg_k_EMsgClientToServerLoadShareCode, FUN_016300
class CGameMsg_k_EMsgClientToServerLoadShareCode : public CServerMessageHandler<31, CMsgClientToServerLoadShareCode> { public: virtual ~CGameMsg_k_EMsgClientToServerLoadShareCode() {} };
static CGameMsg_k_EMsgClientToServerLoadShareCode g_CGameMsg_k_EMsgClientToServerLoadShareCode_11ef3b0;
// src: RTTI CGameMsg_k_EMsgLocalPlayerInventory, FUN_016340
class CGameMsg_k_EMsgLocalPlayerInventory : public CServerMessageHandler<23, CMsgClientToServerLocalPlayerInventory> { public: virtual ~CGameMsg_k_EMsgLocalPlayerInventory() {} };
static CGameMsg_k_EMsgLocalPlayerInventory g_CGameMsg_k_EMsgLocalPlayerInventory_11ef3b8;
// src: RTTI CGameMsg_k_EMsgClientSetDebugNetBuffer, FUN_037080
class CGameMsg_k_EMsgClientSetDebugNetBuffer : public CServerMessageHandler<5, CMsgClientSetDebugNetBuffer> { public: virtual ~CGameMsg_k_EMsgClientSetDebugNetBuffer() {} };
static CGameMsg_k_EMsgClientSetDebugNetBuffer g_CGameMsg_k_EMsgClientSetDebugNetBuffer_11efba0;
