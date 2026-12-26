#pragma once
// src: RTTI (.?AVCBoundedCvar_Predict@@, .?AV?$CConCommandMemberAccessor@VCFPSStats@@@@
//            in client.dll)
//      disasm client.dll:0x8182f0, 0x818310, 0x188e20 (3 unchained fns, 66 B)
// Canonical Source 2 client bounded-cvar and concommand completion methods

#include <stddef.h>
#include <stdint.h>

#ifndef CLIENT_DLL
#define CLIENT_DLL
#endif

// src: Valve public/tier1/convar.h (ConCommandBase + ConVar virtual table slots 0..15)
class CBoundedCvar_Predict {
public:
    virtual ~CBoundedCvar_Predict();
    virtual bool IsCommand() const;
    virtual bool IsFlagSet(int32_t nFlag) const;
    virtual void AddFlags(int32_t nFlags);
    virtual void RemoveFlags(int32_t nFlags);
    virtual int32_t GetFlags() const;
    virtual const char* GetName() const;
    virtual const char* GetHelpText() const;
    virtual bool IsRegistered() const;
    virtual int32_t GetDLLIdentifier() const;
    virtual void CreateBase(const char* pszName, const char* pszHelp, int32_t nFlags);
    virtual void Init();
    virtual void SetValue(const char* pszValue);
    virtual float GetFloat(); // slot 13 (+0x68)
    virtual int32_t GetInt(); // slot 14 (+0x70)
    virtual bool GetBool();   // slot 15 (+0x78)
};

class CFPSStats {
public:
    void OnComplete(const char* pszPartial, struct CConCommandCompletionList& commands);
};

struct CConCommandCompletionList {
    int32_t m_nCount; // +0x00
};

template <typename T>
class CClientConCommandCompletionOps {
public:
    using FnCompletionCallback_t = void (T::*)(const char* pszPartial, CConCommandCompletionList& commands);

    virtual ~CClientConCommandCompletionOps();
    T* m_pOwner;                            // +0x08
    void* m_pCommandCallback;               // +0x10
    FnCompletionCallback_t m_pfnCompletion; // +0x18

    int32_t CommandCompletionCallback(const char* pszPartial, CConCommandCompletionList& commands);
};
