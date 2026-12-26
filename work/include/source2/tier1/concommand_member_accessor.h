#pragma once
// src: public tier1/convar.h CConCommandMemberAccessor / CON_COMMAND_MEMBER_F; RTTI .?AV?$CConCommandMemberAccessor@...@@;
//      constructor expanded four times in client.dll:0x2c6af0 (owner +0x70, command function +0x78, completion function behind it;
//      sizeof 0x98 for an owner class with several bases, 0x88 for one with a single base).
#include "convar.h"

// src: public tier1/convar.h ICommandCompletionCallback; RTTI .?AVICommandCompletionCallback@@ (the +0x68 base)
class ICommandCompletionCallback {
public:
    virtual int CommandCompletionCallback(const char* pPartial, CUtlVector<CUtlString>& commands) = 0;
};

extern void ConCommand_Unregister(ConCommand* pCmd); // src: client.dll:0xbfadb0, server.dll twin; g_pCVar->UnregisterConCommand

template <class T>
class CConCommandMemberAccessor : public ConCommand, public ICommandCallback, public ICommandCompletionCallback {
    typedef ConCommand BaseClass;
    typedef void (T::*FnMemberCommandCallback_t)(const CCommandContext& context, const CCommand& command);
    typedef int (T::*FnMemberCommandCompletionCallback_t)(const char* pPartial, CUtlVector<CUtlString>& commands);

public:
    CConCommandMemberAccessor(T* pOwner, const char* pName, FnMemberCommandCallback_t callback, const char* pHelpString = 0,
                              int64_t flags = 0, FnMemberCommandCompletionCallback_t completionFunc = 0)
        : BaseClass(pName, this, pHelpString, flags, (completionFunc != 0) ? this : NULL)
    {
        m_pOwner = pOwner;
        m_Func = callback;
        m_CompletionFunc = completionFunc;
    }
    ~CConCommandMemberAccessor() override { ConCommand_Unregister(this); }

    virtual void CommandCallback(const CCommandContext& context, const CCommand& command)
    {
        (m_pOwner->*m_Func)(context, command);
    }
    virtual int CommandCompletionCallback(const char* pPartial, CUtlVector<CUtlString>& commands)
    {
        return m_CompletionFunc ? (m_pOwner->*m_CompletionFunc)(pPartial, commands) : 0;
    }

private:
    T* m_pOwner;                                          // +0x70
    FnMemberCommandCallback_t m_Func;                     // +0x78
    FnMemberCommandCompletionCallback_t m_CompletionFunc; // +0x88
};
