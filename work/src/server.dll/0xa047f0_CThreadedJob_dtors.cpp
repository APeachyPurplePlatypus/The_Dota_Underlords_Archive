// src: RTTI (.?AVCThreadedJob@@, .?AV?$CRefCounted1@VIRefCounted@@V?$CRefCountServiceBase@$00VCRefMT@@@@@@, server.dll:0xa047f0 94 B & server.dll:0xa55770 94 B)
#include <cstdint>

extern "C" {
__declspec(dllimport) void ReturnJobManualEventToPool(void* pEvent);
}

class __declspec(dllimport) CThreadMutex {
public:
    ~CThreadMutex();
private:
    uint8_t m_MutexStorage[0x28];
};

class IRefCounted {
public:
    virtual int AddRef() = 0;
    virtual int Release() = 0;
};

class CRefMT {};

template <bool bSelfDelete, typename CRefThreading = CRefMT>
class __declspec(novtable) CRefCountServiceBase {
public:
    virtual ~CRefCountServiceBase() {}
    virtual bool OnFinalRelease() { return true; }

    uint64_t m_nRefCount;
};

template <class BASE1, class REFCOUNT_SERVICE>
class __declspec(novtable) CRefCounted1 : public BASE1, public REFCOUNT_SERVICE {
public:
    virtual ~CRefCounted1() {}
    int AddRef() override { return 0; }
    int Release() override { return 0; }
};

class CThreadedJob : public CRefCounted1<IRefCounted, CRefCountServiceBase<true, CRefMT> > {
public:
    virtual ~CThreadedJob() {
        if (m_pManualEvent) {
            ReturnJobManualEventToPool(m_pManualEvent);
        }
    }

    uint64_t m_nField18;
    CThreadMutex m_Mutex;
    uint64_t m_nField48;
    uint64_t m_nField50;
    uint64_t m_nField58;
    uint64_t m_nField60;
    uint64_t m_nField68;
    void* m_pManualEvent;
    uint64_t m_nField78;
};
static_assert(__builtin_offsetof(CThreadedJob, m_Mutex) == 0x20, "mutex");
static_assert(__builtin_offsetof(CThreadedJob, m_pManualEvent) == 0x70, "event");

class CAsyncWorkJob_a047f0 : public CThreadedJob {
public:
    uint64_t m_nWorkA;
    uint64_t m_nWorkB;
    uint64_t m_nWorkC;
    uint64_t m_nWorkD;
    uint64_t m_nWorkE;
};
static_assert(sizeof(CAsyncWorkJob_a047f0) == 0xa8, "size a047f0");

class CAsyncWorkJob_a55770 : public CThreadedJob {
public:
    uint64_t m_nWorkA;
    uint64_t m_nWorkB;
    uint64_t m_nWorkC;
};
static_assert(sizeof(CAsyncWorkJob_a55770) == 0x98, "size a55770");

CAsyncWorkJob_a047f0* CreateAsyncJob_a047f0() { return new CAsyncWorkJob_a047f0(); }
CAsyncWorkJob_a55770* CreateAsyncJob_a55770() { return new CAsyncWorkJob_a55770(); }
