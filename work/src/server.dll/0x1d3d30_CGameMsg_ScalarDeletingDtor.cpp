// src: RTTI CGameMsg_k_EMsgPlayerLoadPuzzleLeaderboardCommand (generated: game-message scalar deleting destructor, unregisters its id)
#include <stddef.h>
class CGameMsgMgr { public: void Unregister(int nMsgId, void* pHandler); };
CGameMsgMgr* GetGameMsgMgr(); // FUN_2a88d0 (function-local static singleton)
class IServerMessageBufferHandler { public: virtual ~IServerMessageBufferHandler() {} };
void operator delete(void* pMem, size_t nSize) noexcept;
class CMsgClientToServerPuzzleLeaderboardCommand;
template <int kMsgId, class TMsg> class CServerMessageHandler : public IServerMessageBufferHandler {
public:
    virtual ~CServerMessageHandler() { GetGameMsgMgr()->Unregister(kMsgId, this); }
    virtual void Unk_01(); // src: vtable slot 1
};
template <int kMsgId, class TMsg> void CServerMessageHandler<kMsgId, TMsg>::Unk_01() {}
template class CServerMessageHandler<35, CMsgClientToServerPuzzleLeaderboardCommand>;
