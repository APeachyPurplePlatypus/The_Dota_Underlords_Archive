#pragma once
// src: public SDK tier1/callqueue.h (CCallQueueT: QueueCall builds a functor and hands it to QueueFunctorInternal).
//      client.dll:0x5f7170, 0x5f74d0, 0x5f6dc0 expand QueueCall for the queue at 0x10b9e30.
#include <stdint.h>
#include "../tier0_tsqueue.h"
#include "functors.h"

class CCallQueue {
public:
    CCallQueue() : m_nUnk48(0), m_bNoQueue(false), m_bSkipCall(false), m_bInCall(false) {} // src: server.dll:0x79b40
    ~CCallQueue();                                                                          // src: server.dll:0xc44540

    template <typename FUNCTION_RETTYPE, typename FuncArgType1, typename ArgType1>
    void QueueCall(FUNCTION_RETTYPE (*pfnProxied)(FuncArgType1), const ArgType1& arg1) {
        QueueFunctorInternal(CreateFunctor(pfnProxied, arg1));
    }
    template <typename FUNCTION_RETTYPE, typename FuncArgType1, typename FuncArgType2, typename ArgType1, typename ArgType2>
    void QueueCall(FUNCTION_RETTYPE (*pfnProxied)(FuncArgType1, FuncArgType2), const ArgType1& arg1, const ArgType2& arg2) {
        QueueFunctorInternal(CreateFunctor(pfnProxied, arg1, arg2));
    }

    void QueueFunctorInternal(CFunctor* pFunctor) {
        if (!m_bNoQueue)
            m_queue.PushItem(pFunctor);
        else
            RunFunctor(pFunctor);
    }

    int Count() const { return m_queue.Count(); }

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

    CTSQueue<CFunctor*, 0> m_queue; // +0x00
    int64_t m_nUnk40;         // +0x40 (placeholder)
    int16_t m_nUnk48;         // +0x48 (placeholder)
    bool m_bNoQueue;          // +0x4a public SDK name
    bool m_bSkipCall;         // +0x4b guess: name
    bool m_bInCall;           // +0x4c guess: name
};
