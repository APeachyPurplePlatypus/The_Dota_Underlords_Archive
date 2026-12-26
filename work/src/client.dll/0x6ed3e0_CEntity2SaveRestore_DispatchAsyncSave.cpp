// src: str "%s:  %s CEntity2SaveRestore::DispatchAsyncSave\n" / "CEntity2SaveRestore::FinishAsyncSave"
// client.dll:0x6ed3e0 (296 B, build 552)

#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"

struct CUtlStringSR {
    char* m_pString;

    CUtlStringSR() : m_pString(nullptr) {}
    ~CUtlStringSR() {
        if (m_pString) {
            Purge();
        }
    }
    const char* Get() const { return m_pString ? m_pString : ""; }
    void Purge(); // src: client.dll:0xaf4d00
};

extern "C" {
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int32_t channelID, int32_t severity);
__declspec(dllimport) int32_t LoggingSystem_Log(int32_t channelID, int32_t severity, const char* pMessageFormat, ...);
}

extern int32_t g_LogChannelSaveRestore; // src: client.dll:0x1153a7c

class CRefMT {};

class IRefCounted {
public:
    virtual ~IRefCounted() {}
};

class CFunctor {
public:
    virtual ~CFunctor();
    uint64_t m_nFunctorPad08; // +0x08 // RULE-EXCEPTION: filler-member, opaque CFunctor base state before refcount subobject (+0x10)
};

template <int32_t InitialCount, class ThreadingPolicy>
class CRefCountServiceBase : public IRefCounted {
public:
    CRefCountServiceBase() : m_iRefCount(InitialCount) {}
    int32_t m_iRefCount; // +0x18 overall
};

template <class Base, class RefCountService>
class CRefCounted1 : public Base, public RefCountService {
public:
};

class CFuncMemPolicyNone {};

class CEntity2SaveRestore;

class IAsyncSaveQueue {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void EnqueueFunctor(CFunctor* pFunctor, int32_t nPriority, const char* pszName, int32_t nFlags); // slot 23 (+0xb8)
};

class CEntity2SaveRestore {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual CUtlStringSR GetSaveName(); // slot 36 (+0x120)

    uint8_t m_Opaque08[0x79];    // +0x08..+0x81 // RULE-EXCEPTION: filler-member, opaque save/restore state before +0x81
    bool m_bAsyncSavePending;    // +0x81
    uint8_t m_Opaque82[0x16];    // +0x82..+0x98 // RULE-EXCEPTION: filler-member, opaque save/restore state before +0x98
    IAsyncSaveQueue* m_pQueue;   // +0x98
    uint8_t m_OpaqueA0[0x08];    // +0xa0..+0xa8 // RULE-EXCEPTION: filler-member, opaque save/restore state before +0xa8
    bool m_bUseAsyncQueue;       // +0xa8

    void FinishAsyncSave();  // src: client.dll:0x6ed1d0
    void DispatchAsyncSave(); // src: client.dll:0x6ed3e0
};
static_assert(offsetof(CEntity2SaveRestore, m_bAsyncSavePending) == 0x81, "m_bAsyncSavePending");
static_assert(offsetof(CEntity2SaveRestore, m_pQueue) == 0x98, "m_pQueue");
static_assert(offsetof(CEntity2SaveRestore, m_bUseAsyncQueue) == 0xa8, "m_bUseAsyncQueue");

template <class ObjectType, class MemberFnType, class Base, class MemPolicy>
class CMemberFunctor0 : public Base {
public:
    MemberFnType m_pFn;     // +0x20
    ObjectType m_pObj;      // +0x28

    CMemberFunctor0(ObjectType pObj, MemberFnType pFn)
        : m_pFn(pFn), m_pObj(pObj) {}
};

using AsyncSaveFunctor_t = CMemberFunctor0<
    CEntity2SaveRestore*,
    void (CEntity2SaveRestore::*)(),
    CRefCounted1<CFunctor, CRefCountServiceBase<1, CRefMT>>,
    CFuncMemPolicyNone>;
static_assert(sizeof(AsyncSaveFunctor_t) == 0x30, "AsyncSaveFunctor_t size");

void CEntity2SaveRestore::DispatchAsyncSave() {
    m_bAsyncSavePending = true;
    LoggingSystem_IsChannelEnabled(g_LogChannelSaveRestore, 0) &&
        LoggingSystem_Log(
            g_LogChannelSaveRestore,
            0,
            "%s:  %s CEntity2SaveRestore::DispatchAsyncSave\n",
            "CL",
            GetSaveName().Get());
    IAsyncSaveQueue* pQueue = m_pQueue;
    if (pQueue && m_bUseAsyncQueue) {
        AsyncSaveFunctor_t* pFunctor = new AsyncSaveFunctor_t(this, &CEntity2SaveRestore::FinishAsyncSave);
        pQueue->EnqueueFunctor(pFunctor, 0, "CEntity2SaveRestore::FinishAsyncSave", 8);
    } else {
        FinishAsyncSave();
    }
}
