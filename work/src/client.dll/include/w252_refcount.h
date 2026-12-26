#pragma once
// src: public/tier1/refcount.h and public/tier1/smartptr.h (Source SDK 2013), as used in this build:
//      RTTI .?AV?$CRefCountServiceBase@$00VCRefMT@@@@ and .?AV?$CRefCounted1@VIVideoPlayer@@V?$CRefCountServiceBase@$00VCRefMT@@@@@@
//      (client.dll); CRefCounted1<IVideoPlayer> keeps the service vtable at +0x08 and m_iRefs at +0x10,
//      OnFinalRelease = client.dll:0x74430 (returns true).

#include <intrin.h>
#include <stddef.h>

// volatile: public/tier0/threadtools.h signature (ThreadInterlockedIncrement/Decrement take a volatile pointer)
inline long ThreadInterlockedIncrement(long volatile* p) { return _InterlockedIncrement(p); }
// volatile: same tier0 threadtools.h signature
inline long ThreadInterlockedDecrement(long volatile* p) { return _InterlockedDecrement(p); }

class CRefMT {
public:
    static int Increment(int* p) { return ThreadInterlockedIncrement((long*)p); }
    static int Decrement(int* p) { return ThreadInterlockedDecrement((long*)p); }
};

template <const bool bSelfDelete, typename CRefThreading = CRefMT>
class CRefCountServiceBase {
protected:
    CRefCountServiceBase() : m_iRefs(1) {}
    virtual ~CRefCountServiceBase() {}
    virtual bool OnFinalRelease() { return true; }

    int GetRefCount() const { return m_iRefs; }
    int DoAddRef() { return CRefThreading::Increment(&m_iRefs); }
    int DoRelease() {
        int result = CRefThreading::Decrement(&m_iRefs);
        if (result)
            return result;
        if (OnFinalRelease() && bSelfDelete)
            delete this;
        return 0;
    }

private:
    int m_iRefs;
};

typedef CRefCountServiceBase<true, CRefMT> CRefCountServiceMT;

template <class BASE1, class REFCOUNT_SERVICE = CRefCountServiceMT>
class CRefCounted1 : public BASE1, public REFCOUNT_SERVICE {
public:
    virtual ~CRefCounted1() {}
    int AddRef() { return REFCOUNT_SERVICE::DoAddRef(); }
    int Release() { return REFCOUNT_SERVICE::DoRelease(); }
};

class CRefCountAccessor {
public:
    template <class T>
    static void AddRef(T* pObj) { pObj->AddRef(); }

    template <class T>
    static void Release(T* pObj) { pObj->Release(); }
};

template <typename T, class RefCountAccessor = CRefCountAccessor>
class CSmartPtr {
public:
    CSmartPtr() { m_pObj = NULL; }
    CSmartPtr(T* pObj) { m_pObj = NULL; *this = pObj; }
    CSmartPtr(const CSmartPtr<T, RefCountAccessor>& other) { m_pObj = NULL; *this = other; }
    ~CSmartPtr() {
        if (m_pObj)
            RefCountAccessor::Release(m_pObj);
    }

    T* operator=(T* pObj) {
        if (pObj == m_pObj)
            return pObj;
        if (pObj)
            RefCountAccessor::AddRef(pObj);
        if (m_pObj)
            RefCountAccessor::Release(m_pObj);
        m_pObj = pObj;
        return pObj;
    }
    void operator=(const CSmartPtr<T, RefCountAccessor>& other) { *this = other.m_pObj; }

    T* operator->() { return m_pObj; }
    const T* operator->() const { return m_pObj; }
    bool IsValid() const { return m_pObj != NULL; }
    T* GetObject() const { return m_pObj; }

private:
    T* m_pObj;
};
