// src: RTTI (.?AV?$CConCommandMemberAccessor@VC_Peer2PeerGenericMessages@@@@ in client.dll,
//            vtables 0xe76df0 / 0xe76d78 / 0xe76d88)
//      str ("p2p_ping" @ 0xe74318, "Ping a peer." @ 0xe74328)
//      disasm client.dll:0x043f60 (170 B), atexit dtor client.dll:0xc7d230 (188 B)

#include <stddef.h>
#include <stdint.h>

#include "source2/concommand_base.h"
#include "source2/tier1/utlvector.h"

class ICommandCallback {
public:
    virtual void CommandCallback(const CCommandContext& context, const CCommand& command) = 0;
};

class ICommandCompletionCallback {
public:
    virtual int CommandCompletionCallback(const char* pPartial, CUtlVector<CUtlString>& commands) = 0;
};

extern void ConCommand_Unregister(ConCommand* pCmd); // src: client.dll:0xbfadb0

template <class T>
class CConCommandMemberAccessor : public ConCommand, public ICommandCallback, public ICommandCompletionCallback {
public:
    typedef void (T::*FnMemberCommandCallback_t)(const CCommandContext& context, const CCommand& command);
    typedef int (T::*FnMemberCommandCompletionCallback_t)(const char* pPartial, CUtlVector<CUtlString>& commands);

    CConCommandMemberAccessor(T* pOwner, const char* pName, FnMemberCommandCallback_t callback,
                              const char* pHelpString = 0, uint64_t flags = 0,
                              FnMemberCommandCompletionCallback_t completionFunc = 0)
        : ConCommand(pName, static_cast<ICommandCallback*>(this), pHelpString, flags,
                     completionFunc ? static_cast<ICommandCompletionCallback*>(this) : nullptr) {
        m_CompletionFunc = completionFunc;
        m_pOwner = pOwner;
        m_Func = callback;
    }

    ~CConCommandMemberAccessor() override { ConCommand_Unregister(this); }

    void CommandCallback(const CCommandContext& context, const CCommand& command) override {
        (m_pOwner->*m_Func)(context, command);
    }

    int CommandCompletionCallback(const char* pPartial, CUtlVector<CUtlString>& commands) override {
        if (!m_CompletionFunc)
            return 0;
        return (m_pOwner->*m_CompletionFunc)(pPartial, commands);
    }

    T* m_pOwner;                                      // +0x70
    FnMemberCommandCallback_t m_Func;                 // +0x78
    FnMemberCommandCompletionCallback_t m_CompletionFunc; // +0x80
};

class C_Peer2PeerGenericMessages {
public:
    C_Peer2PeerGenericMessages()
        : m_CmdP2PPing(this, "p2p_ping", &C_Peer2PeerGenericMessages::CmdP2PPing, "Ping a peer.")
        , m_vecPendingPings() {}

    void CmdP2PPing(const CCommandContext& context, const CCommand& command); // src: client.dll:0x7fd440; guess: name

    CConCommandMemberAccessor<C_Peer2PeerGenericMessages> m_CmdP2PPing; // +0x00
    CUtlVector<uint64_t> m_vecPendingPings;                             // +0x88
};
static_assert(offsetof(C_Peer2PeerGenericMessages, m_vecPendingPings) == 0x88,
              "C_Peer2PeerGenericMessages::m_vecPendingPings");

static C_Peer2PeerGenericMessages g_Peer2PeerGenericMessages;
