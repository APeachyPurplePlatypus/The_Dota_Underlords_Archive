#pragma once
// src: public/vstdlib/jobthread.h (Source 2 IThreadPool : IRefCounted) + live Windows verification
//      on imp:vstdlib.dll!g_pThreadPool (client.dll IAT 0xc89d30, server.dll IAT 0xc4cb48):
//        slot 5  (+0x28): Stop(int) (client.dll:0xbc7380)
//        slot 8  (+0x40): NumThreads() (client.dll:0x2c427a, server.dll:0x7b6275)
//        slot 9  (+0x48): NumIdleThreads() (client.dll:0xbca0ef, server.dll:0x1b916d)
//        slot 10 (+0x50): IsThreadPoolThread() (client.dll:0x2c4289, returns bool)
//        slot 13 (+0x68): YieldWait(CJob**, int, bool, unsigned) (client.dll:0xbca234, server.dll:0x1cd31e)
//        slot 14 (+0x70): YieldWaitEvents(CThreadEvent**, int, bool, unsigned) (client.dll:0xc21b11)
//        slot 23 (+0xb8): AddFunctorInternal(CFunctor*, CJob**, const char*, unsigned) (client.dll:0xbca1e4)

#include <stdint.h>

#ifndef SOURCE2_ITHREADPOOL_DEFINED
#define SOURCE2_ITHREADPOOL_DEFINED

class CJob;
class CFunctor;
class CThreadEvent;

class IThreadPool {
public:
    virtual int AddRef() = 0;                                                                                      // slot 0  (+0x00)
    virtual int Release() = 0;                                                                                     // slot 1  (+0x08)
    virtual ~IThreadPool() = 0;                                                                                    // slot 2  (+0x10)
    virtual bool Start(const void* pStartParams = nullptr) = 0;                                                    // slot 3  (+0x18)
    virtual bool StartWithName(const void* pStartParams, const char* pszNameOverride) = 0;                         // slot 4  (+0x20)
    virtual void Stop(int nTimeout = -1) = 0;                                                                      // slot 5  (+0x28)
    virtual unsigned int GetJobCount() = 0;                                                                        // slot 6  (+0x30)
    virtual int GetMaxThreads() = 0;                                                                               // slot 7  (+0x38)
    virtual int NumThreads() = 0;                                                                                  // slot 8  (+0x40)
    virtual int NumIdleThreads() = 0;                                                                              // slot 9  (+0x48)
    virtual bool IsThreadPoolThread() = 0;                                                                         // slot 10 (+0x50)
    virtual int SuspendExecution() = 0;                                                                            // slot 11 (+0x58)
    virtual int ResumeExecution() = 0;                                                                             // slot 12 (+0x60)
    virtual int YieldWait(CJob** ppJobs, int nJobs, bool bWaitAll = true, unsigned int nTimeout = 0xffffffffu) = 0; // slot 13 (+0x68)
    virtual int YieldWaitEvents(CThreadEvent** ppEvents, int nEvents, bool bWaitAll = true, unsigned int nTimeout = 0xffffffffu) = 0; // slot 14 (+0x70)
    virtual void Yield(unsigned int nTimeout) = 0;                                                                 // slot 15 (+0x78)
    virtual void AddJob(CJob* pJob) = 0;                                                                           // slot 16 (+0x80)
    virtual void AddFunctor(CFunctor* pFunctor, CJob** ppJob = nullptr, const char* pszDescription = nullptr, unsigned int nFlags = 0) = 0; // slot 17 (+0x88)
    virtual void ChangePriority(CJob* pJob, int nPriority) = 0;                                                    // slot 18 (+0x90)
    virtual int ExecuteToPriority(int nToPriority, void* pfnFilter = nullptr) = 0;                                 // slot 19 (+0x98)
    virtual int AbortAll() = 0;                                                                                    // slot 20 (+0xa0)
    virtual void AddPerFrameJob(CJob* pJob) = 0;                                                                   // slot 21 (+0xa8)
    virtual void TpSlot22() = 0;
    virtual void AddFunctorInternal(CFunctor* pFunctor, CJob** ppJob = nullptr, const char* pszDescription = nullptr, unsigned int nFlags = 0) = 0; // slot 23 (+0xb8)
    virtual CJob* GetDummyJob() = 0;                                                                               // slot 24 (+0xc0)
    virtual void Distribute(bool bDistribute = true, int* pAffinityTable = nullptr) = 0;                           // slot 25 (+0xc8)
};

extern "C" __declspec(dllimport) IThreadPool* g_pThreadPool;
extern "C" __declspec(dllimport) void DestroyThreadPool(IThreadPool* pPool);

#endif // SOURCE2_ITHREADPOOL_DEFINED
