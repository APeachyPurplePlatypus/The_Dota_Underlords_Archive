#pragma once
// src: public Source SDK tier1/convar.h CConCommandMemberAccessor: a console command whose callbacks are member functions of its
//      owner. RTTI .?AV?$CConCommandMemberAccessor@V<owner>@@@@ (bases ConCommand, ICommandCallback at +0x60,
//      ICommandCompletionCallback at +0x68). The order of the constructor's stores: server.dll:0x767efb..0x767f39.
#include "tier1/convar.h"

class ICommandCompletionCallback {
public:
    virtual int32_t CommandCompletionCallback(const char* pszPartial, CUtlVector<CUtlString>& commands) = 0;
};

template <class T>
class CConCommandMemberAccessor : public ConCommand, public ICommandCallback, public ICommandCompletionCallback {
public:
    typedef void (T::*FnMemberCommandCallback_t)(const CCommandContext& context, const CCommand& command);
    typedef int32_t (T::*FnMemberCommandCompletionCallback_t)(const char* pszPartial, CUtlVector<CUtlString>& commands);

    CConCommandMemberAccessor(T* pOwner, const char* pszName, FnMemberCommandCallback_t callback, const char* pszHelp,
                              uint64_t nFlags = 0, FnMemberCommandCompletionCallback_t completion = nullptr)
        : ConCommand(pszName, this, pszHelp, nFlags, completion ? this : nullptr),
          m_pOwner(pOwner),
          m_Func(callback),
          m_CompletionFunc(completion) {}

    ~CConCommandMemberAccessor() override { Shutdown(); }

    void Shutdown(); // src: server.dll:0xbdc410, client.dll:0xbfadb0

    void CommandCallback(const CCommandContext& context, const CCommand& command) override;
    int32_t CommandCompletionCallback(const char* pszPartial, CUtlVector<CUtlString>& commands) override;

    T* m_pOwner;                                          // +0x70
    FnMemberCommandCallback_t m_Func;                     // +0x78
    FnMemberCommandCompletionCallback_t m_CompletionFunc; // +0x88
};
