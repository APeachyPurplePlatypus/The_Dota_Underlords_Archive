#pragma once
// src: public Source 2 SDK vscript/ivscript.h (IScriptVM, CScriptScopeT, DEFINE_SCRIPT_PROXY_*);
//      server.dll:0xb1b2d0, 0xb1b500, 0xb1b730 (calls of script functions with one string argument)
#include "../tier1/utlstring.h"
#include "../tier1/utlvector.h"
#include "../variant.h"
#include "hscript.h"

struct ScriptClassDesc_t;

enum ScriptStatus_t { // public SDK
    SCRIPT_ERROR = -1,
    SCRIPT_DONE,
    SCRIPT_RUNNING,
};

// src: public Source 2 SDK public/variant.h CVariantBase::operator=(HSCRIPT). A function here and not a member of variant.h.
//      guess: name
inline void AssignVariant(CVariant& value, HSCRIPT hScript) {
    value.Clear();
    value.m_pData = hScript;
    value.m_type = FIELD_HSCRIPT;
}

// Only the slots called here have a name; public SDK names.
class IScriptVM {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void* GetInternalVM() = 0; // slot 4 (+0x20) guess: name; client.dll:0x2ccc1f hands the pointer to the debugger
    virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0;
    virtual ScriptStatus_t Run(HSCRIPT hScript, HSCRIPT hScope, bool bWait) = 0; // slot 11 (+0x58)
    virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void ReleaseScript(HSCRIPT hScript) = 0; // slot 14 (+0x70)
    virtual HSCRIPT CreateScope(const char* pszScope, HSCRIPT hParent = nullptr) = 0; // slot 15 (+0x78) src: server.dll:0xb19b90
    virtual void Slot16() = 0;
    virtual void ReleaseScope(HSCRIPT hScope) = 0; // slot 17 (+0x88) src: server.dll:0x3c0dd0
    // slot 18 (+0x90). guess: the third parameter
    virtual HSCRIPT LookupFunction(const char* pszFunction, HSCRIPT hScope, bool bReserved = false) = 0;
    virtual void ReleaseFunction(HSCRIPT hFunction) = 0; // slot 19 (+0x98) src: server.dll:0x3c0dd0
    // slot 20 (+0xa0)
    virtual ScriptStatus_t ExecuteFunction(HSCRIPT hFunction, CVariant* pArgs, int nArgs, CVariant* pReturn,
                                           HSCRIPT hScope, bool bWait) = 0;
    virtual void Slot21() = 0; virtual void Slot22() = 0;
    virtual HSCRIPT RegisterInstance(ScriptClassDesc_t* pDesc, void* pInstance) = 0; // slot 23 (+0xb8) src: server.dll:0xb3dca0
    virtual void Slot24() = 0;
    virtual void RemoveInstance(HSCRIPT hInstance) = 0; // slot 25 (+0xc8) src: server.dll:0xb3dca0
    // slot 26 (+0xd0)
    virtual void* GetInstanceValue(HSCRIPT hInstance, ScriptClassDesc_t* pExpectedType) = 0;
    virtual void Slot27() = 0; virtual void Slot28() = 0; virtual void Slot29() = 0;
    // slot 31 (+0xf8): overloads stand in the vtable in reverse order. src: client.dll:0x2cc885, server.dll:0x40d4b5, public SDK vscript/ivscript.h
    virtual bool SetValue(HSCRIPT hScope, const char* pszKey, const char* pszValue) = 0;
    virtual bool SetValue(HSCRIPT hScope, const char* pszKey, const CVariant& value) = 0; // slot 30 (+0xf0) src: server.dll:0xb19b90
    virtual void Slot32() = 0;
    virtual void CreateTable(CVariant& table) = 0; // slot 33 (+0x108) public SDK name; src: client.dll:0xa688a0
    virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual int GetNumElements(HSCRIPT hTable) = 0; // slot 36 (+0x120) public SDK name; src: client.dll:0x27b290
    // slot 37 (+0x128) public SDK; returns the next iterator. src: client.dll:0x27b290
    virtual int GetKeyValue(HSCRIPT hTable, int nIterator, CVariant* pKey, CVariant* pValue) = 0;
    virtual void Slot38() = 0;
    virtual bool GetValue(HSCRIPT hScope, const char* pszKey, CVariant* pValue) = 0; // slot 40 (+0x140) src: client.dll:0x27ceb0
    // slot 39 (+0x138): overloads stand in the vtable in reverse order. src: client.dll:0xa6e550 guess: name
    virtual bool GetValue(HSCRIPT hArray, int nIndex, CVariant* pValue) = 0;
    virtual void Slot41() = 0; virtual void Slot42() = 0;
    // slot 43 (+0x158)
    virtual void ReleaseValue(CVariant& value) = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0;
    virtual int GetArrayCount(HSCRIPT hArray) = 0; // slot 47 (+0x178) public SDK name; src: client.dll:0xa6e550
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0;
    virtual void CollectGarbage(const char* pszUnk, bool bUnk) = 0; // slot 51 (+0x198) public SDK name; src: client.dll:0x27d9e0
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual HSCRIPT CopyFunction(HSCRIPT hFunction) = 0; // slot 57 (+0x1c8) src: server.dll:0x3a599b guess: name
    // slot 58 (+0x1d0), 1: the file was not found. guess: name; src: server.dll:0xb3da80
    virtual int LoadScriptFile(const char* pszPath, const char* pszPathID, HSCRIPT* phScript) = 0;

    // public SDK; src: server.dll:0x40d8a0
    template <typename ARG_TYPE_1, typename ARG_TYPE_2>
    ScriptStatus_t Call(HSCRIPT hFunction, HSCRIPT hScope, bool bWait, CVariant* pReturn, ARG_TYPE_1 arg1, ARG_TYPE_2 arg2) {
        CVariant args[2];
        AssignVariant(args[0], arg1);
        AssignVariant(args[1], arg2);
        return ExecuteFunction(hFunction, args, 2, pReturn, hScope, bWait);
    }

    template <typename T>
    HSCRIPT RegisterInstance(T* pInstance) { // public SDK
        return RegisterInstance(GetScriptDesc(pInstance), pInstance);
    }

    template <typename T>
    T* GetInstanceValue(const CVariant& value) { // public SDK, there with an HSCRIPT; guess: takes the variant here
        return static_cast<T*>(GetInstanceValue(static_cast<HSCRIPT>(value.m_pData), GetScriptDesc(static_cast<T*>(nullptr))));
    }
};

extern IScriptVM* g_pScriptVM; // src: server.dll:0x125e668

// src: public Source 2 SDK tier1/utlvector.h CUtlVectorConservative: one pointer to a block with the count in front
template <class T>
class CUtlVectorConservative {
public:
    CUtlVectorConservative() : m_pData(nullptr) {} // src: server.dll:0xb3c59c
    // src: server.dll:0xb1f120, client.dll:0xa4d200 (199 B) for HSCRIPT*
    int AddToTail(const T& src) {
        int iNew = Count();
        EnsureCapacity(Count() + 1);
        m_pData->m_Elements[iNew] = src;
        m_pData->m_Size++;
        return iNew;
    }
    // src: server.dll:0x3c0dd0 (a vector without a block is empty)
    int Count() const { return m_pData ? m_pData->m_Size : 0; }
    T& operator[](int i) { return m_pData->m_Elements[i]; }
    void Purge() {
        if (m_pData) {
            g_pMemAlloc->Free(m_pData);
            m_pData = nullptr;
        }
    }

private:
    void EnsureCapacity(int num) {
        if (num <= Count())
            return;
        size_t nNeeded = sizeof(Data_t) + num * sizeof(T);
        if (!m_pData) {
            m_pData = static_cast<Data_t*>(g_pMemAlloc->Alloc(nNeeded));
            m_pData->m_Size = 0;
        } else if (nNeeded > g_pMemAlloc->GetSize(m_pData)) {
            m_pData = static_cast<Data_t*>(g_pMemAlloc->Realloc(m_pData, static_cast<int>(nNeeded)));
        }
    }

    struct Data_t {
        int m_Size;
        T m_Elements[]; // the size of the block is 8 + num * 8 (client.dll:0xa4d22e)
    };
    Data_t* m_pData;
};

// Text of a value: a C string is copied through a buffer of its own length, everything else through 256 characters;
// a value without a text form empties the string. guess: name
inline void AssignVariantToString(const CVariant& value, CUtlString* pDest) {
    int nBufSize = (value.m_type == FIELD_CSTRING && value.m_pszString) ? static_cast<int>(strlen(value.m_pszString)) + 1 : 256;
    CUtlVector<char> buffer;
    buffer.SetCountNonDestructively(nBufSize);
    if (value.ToString(buffer.Base(), buffer.Count())) {
        pDest->Set(buffer.Base());
    } else {
        pDest->Purge();
    }
}

class CScriptScope {
public:
    CScriptScope() : m_hScope(nullptr), m_flags(0) {} // public SDK CScriptScopeT; src: server.dll:0xb3c595

    template <typename ARG_TYPE_1>
    ScriptStatus_t Call(HSCRIPT hFunction, CVariant* pReturn, ARG_TYPE_1 arg1) {
        CVariant args[1] = { CVariant(arg1) };
        return g_pScriptVM->ExecuteFunction(hFunction, args, 1, pReturn, m_hScope, true);
    }

    // src: public Source SDK 2013 ivscript.h CScriptScopeT::Term; server.dll:0x3c0dd0, client.dll:0x27f300
    void Term();

    enum Flags_t { EXTERNAL = 0x01 }; // SDK: the scope belongs to somebody else

    HSCRIPT m_hScope;                               // +0x00
    CUtlVectorConservative<HSCRIPT*> m_FuncHandles; // +0x08
    int m_flags;                                    // +0x10 SDK name
};
