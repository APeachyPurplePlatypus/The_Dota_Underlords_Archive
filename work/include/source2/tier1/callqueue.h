#pragma once
// src: public SDK tier1/callqueue.h (CCallQueueT / CCallQueue: QueueCall builds a functor and hands it to QueueFunctorInternal).
//      client.dll:0x5f7170, 0x5f74d0, 0x5f6dc0 expand QueueCall for the queue at 0x10b9e30;
//      client.dll:0x2cfb60 (ParallelCallQueued), 0xc14f70 (CopyAttrFrom), 0xc15830 (FillAttr), 0xc16db0 (LinearToGamma).
#include <stdint.h>
#include "../tier0_tsqueue.h"
#include "functors.h"

class IThreadPool;

// src: public SDK tier1/callqueue.h CCallQueueT
template <typename QUEUE_TYPE = CTSQueue<CFunctor*, 0> >
class CCallQueueT {
public:
    CCallQueueT() : m_nUnk48(0), m_bNoQueue(false), m_bSkipCall(false), m_bInCall(false) {} // src: server.dll:0x79b40

    template <typename FUNCTION_RETTYPE, typename FuncArgType1, typename ArgType1>
    void QueueCall(FUNCTION_RETTYPE (*pfnProxied)(FuncArgType1), const ArgType1& arg1) {
        QueueFunctorInternal(CreateFunctor(pfnProxied, arg1));
    }
    template <typename FUNCTION_RETTYPE, typename FuncArgType1, typename FuncArgType2, typename ArgType1, typename ArgType2>
    void QueueCall(FUNCTION_RETTYPE (*pfnProxied)(FuncArgType1, FuncArgType2), const ArgType1& arg1, const ArgType2& arg2) {
        QueueFunctorInternal(CreateFunctor(pfnProxied, arg1, arg2));
    }
    template <typename OBJECT_TYPE, typename FUNCTION_CLASS, typename FUNCTION_RETTYPE,
              typename FA1, typename FA2, typename FA3, typename FA4, typename FA5, typename FA6,
              typename A1, typename A2, typename A3, typename A4, typename A5, typename A6>
    void QueueCall(OBJECT_TYPE* pObject, FUNCTION_RETTYPE (FUNCTION_CLASS::*pfnProxied)(FA1, FA2, FA3, FA4, FA5, FA6),
                   A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6) {
        typedef FUNCTION_RETTYPE (FUNCTION_CLASS::*FuncType)(FA1, FA2, FA3, FA4, FA5, FA6);
        QueueFunctorInternal(new CMemberFunctor6<OBJECT_TYPE*, FuncType, A1, A2, A3, A4, A5, A6>(pObject, pfnProxied, a1, a2, a3, a4, a5, a6));
    }
    template <typename OBJECT_TYPE, typename FUNCTION_CLASS, typename FUNCTION_RETTYPE,
              typename FA1, typename FA2, typename FA3, typename FA4, typename FA5, typename FA6, typename FA7,
              typename A1, typename A2, typename A3, typename A4, typename A5, typename A6, typename A7>
    void QueueCall(OBJECT_TYPE* pObject, FUNCTION_RETTYPE (FUNCTION_CLASS::*pfnProxied)(FA1, FA2, FA3, FA4, FA5, FA6, FA7),
                   A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7) {
        typedef FUNCTION_RETTYPE (FUNCTION_CLASS::*FuncType)(FA1, FA2, FA3, FA4, FA5, FA6, FA7);
        QueueFunctorInternal(new CMemberFunctor7<OBJECT_TYPE*, FuncType, A1, A2, A3, A4, A5, A6, A7>(pObject, pfnProxied, a1, a2, a3, a4, a5, a6, a7));
    }

    void QueueFunctorInternal(CFunctor* pFunctor) {
        CFunctor* pTmp = pFunctor;
        if (!m_bNoQueue)
            m_queue.PushItem(pTmp);
        else
            RunFunctor(pFunctor);
    }

    int Count() const { return m_queue.Count(); }

    // src: public SDK tier1/callqueue.h Flush (expanded in ~CCallQueue in client.dll:0xc14f70, 0xc15830, 0xc16db0)
    void Flush() {
        CFunctor* pNull = nullptr;
        m_queue.PushItem(pNull);
        CFunctor* pFunctor;
        while (m_queue.PopItem(&pFunctor) && pFunctor) {
            pFunctor->Release();
        }
        m_bSkipCall = false;
    }

    // src: public SDK CallQueued; expanded at client.dll:0x6ed323 and server.dll:0x728bc3
    void CallQueued() {
        int nQueued = m_queue.Count();
        m_bInCall = true;
        if (nQueued) {
            m_queue.PushItem(nullptr);
            CFunctor* pFunctor;
            while (m_queue.PopItem(&pFunctor) && pFunctor) {
                if (!m_bSkipCall)
                    (*pFunctor)();
                pFunctor->Release();
            }
        }
        m_bSkipCall = false;
        m_bInCall = false;
    }

    // The call without a queue; a functor may ask for the next call to be left out. guess: name
    void RunFunctor(CFunctor* pFunctor) {
        m_bInCall = true;
        if (!m_bSkipCall)
            (*pFunctor)();
        m_bInCall = false;
        pFunctor->Release();
        m_bSkipCall = false;
    }

    QUEUE_TYPE m_queue; // +0x00
    int64_t m_nUnk40;   // +0x40 (placeholder)
    int16_t m_nUnk48;   // +0x48 (placeholder)
    bool m_bNoQueue;    // +0x4a public SDK name
    bool m_bSkipCall;   // +0x4b guess: name
    bool m_bInCall;     // +0x4c guess: name
};

class alignas(16) CCallQueue : public CCallQueueT<> {
public:
    CCallQueue() = default;
#ifdef TIER1_CALLQUEUE_INLINE_DTOR
    // src: public SDK tier1/callqueue.h (inline form expanded in client.dll:0xc14f70, 0xc15830, 0xc16db0)
    ~CCallQueue() { Flush(); }
#else
    ~CCallQueue(); // src: server.dll:0xc44540
#endif

    // src: client.dll:0x2cfb60 (448 B) and expanded in client.dll:0xc16db0 (CSOAContainer::LinearToGamma)
    void ParallelCallQueued(const char* pName, IThreadPool* pPool);
};
