#pragma once
// src: header name from the assert path "public\tier1\eventdispatcher.h" (server.dll:0x76bedc, inside the listener registration 0x76be80);
//      class layers, struct and member names: public hl2sdk (dota branch) engine/eventdispatcher.h. The map type of this build is a CUtlMap,
//      from the growth assert at server.dll:0xeed040. The methods are not in the public header: their names are guesses.

#include <stddef.h>
#include <stdint.h>

#include "../tier0_fastmutex.h"
#include "utldelegate.h"
#include "utlmap.h"
#include "utlvector.h"

class CSchemaClassInfo;

// Thread-safe dispatcher without the event map, which CEventDispatcher_Identified adds.
struct CEventDispatcher_Base {
    struct EventListenerInfo_t {
        CUtlAbstractDelegate m_Delegate; // +0x00
        const char* m_pszName;           // +0x10
        int m_nPriority;                 // +0x18
        uint8_t m_nDelegateParamCount;   // +0x1c
        bool m_bDelegateReturnsVoid;     // +0x1d
    };

    typedef CUtlVector<EventListenerInfo_t> ListenerList_t;

    // One running dispatch. A change of its list moves its position and the positions it still has to visit.
    struct DelegateIterator_Base_t {
        ListenerList_t* pListeners;                    // +0x00
        CUtlVectorFixedGrowable<int, 4> skipListeners; // +0x08, ascending
        int nCurrent;                                  // +0x30
        DelegateIterator_Base_t* pNext;                // +0x38
        bool bIteratingForward;                        // +0x40
        bool bIsInListenerTelemetryScope;              // +0x41
    };

    // src: server.dll:0xbf8280 (AddListener), 0xbf8590 (RemoveListener), client.dll:0xc12340 (NextListener; guess: name)
    void AddListener(const CUtlAbstractDelegate& delegate, int nDelegateParamCount, bool bDelegateReturnsVoid, ListenerList_t& listeners,
                     int nPriority, const char* pszName);
    bool RemoveListener(const CUtlAbstractDelegate& delegate, ListenerList_t& listeners);
    EventListenerInfo_t* NextListener(DelegateIterator_Base_t* pIterator);

    CThreadFastMutex m_Lock;                     // +0x00
    DelegateIterator_Base_t* m_pActiveIterators; // +0x10
};
static_assert(sizeof(CEventDispatcher_Base::EventListenerInfo_t) == 0x20, "EventListenerInfo_t size");
static_assert(offsetof(CEventDispatcher_Base::DelegateIterator_Base_t, nCurrent) == 0x30, "DelegateIterator_Base_t::nCurrent");
static_assert(offsetof(CEventDispatcher_Base::DelegateIterator_Base_t, pNext) == 0x38, "DelegateIterator_Base_t::pNext");
static_assert(offsetof(CEventDispatcher_Base, m_pActiveIterators) == 0x10, "CEventDispatcher_Base::m_pActiveIterators");

// The events are identified by their schema class.
struct CEventIDManager_Default {
    typedef const CSchemaClassInfo* EventID_t;
    template <class Event> static EventID_t GetEventID();
};

// A listener list for each event.
template <typename T>
struct CEventDispatcher_Identified : CEventDispatcher_Base {
    typedef typename T::EventID_t EventID_t;

    struct DelegateIterator_t : DelegateIterator_Base_t {
        EventID_t m_EventID; // +0x48
    };

    void RegisterListener(const CUtlAbstractDelegate& delegate, int nDelegateParamCount, bool bDelegateReturnsVoid, EventID_t eventID, int nPriority,
                          const char* pszName);
    void UnregisterListener(const CUtlAbstractDelegate& delegate, EventID_t eventID);

    CUtlMap<EventID_t, ListenerList_t, unsigned int> m_EventListenerMap; // +0x18
};

template <typename T>
struct CEventDispatcher : CEventDispatcher_Identified<T> {
    template <class Event, class X>
    void RegisterEventListener(X* pObject, void (X::*pHandler)(const Event&), const char* pszName) {
        typename T::EventID_t eventID = T::template GetEventID<Event>();
        CUtlDelegate<void(const Event&)> delegate(pObject, pHandler);
        this->RegisterListener(delegate.GetAbstractDelegate(), 1, true, eventID, 0, pszName);
    }
    template <class Event, class X>
    void UnregisterEventListener(X* pObject, void (X::*pHandler)(const Event&)) {
        typename T::EventID_t eventID = T::template GetEventID<Event>();
        CUtlDelegate<void(const Event&)> delegate(pObject, pHandler);
        this->UnregisterListener(delegate.GetAbstractDelegate(), eventID);
    }
};

template <typename T>
void CEventDispatcher_Identified<T>::RegisterListener(const CUtlAbstractDelegate& delegate, int nDelegateParamCount, bool bDelegateReturnsVoid,
                                                      EventID_t eventID, int nPriority, const char* pszName) {
    if (!eventID)
        return;

    CAutoLockT<CThreadFastMutex> lock(m_Lock, "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\eventdispatcher.h", 0x481);
    unsigned int i = m_EventListenerMap.FindKey(eventID);
    if (!m_EventListenerMap.IsValidIndex(i)) {
        i = m_EventListenerMap.Insert(eventID);
        // The map may have moved its lists: the running iterations look theirs up again.
        for (DelegateIterator_t* pIterator = static_cast<DelegateIterator_t*>(m_pActiveIterators); pIterator;
             pIterator = static_cast<DelegateIterator_t*>(pIterator->pNext)) {
            if (pIterator->pListeners)
                pIterator->pListeners = &m_EventListenerMap[m_EventListenerMap.FindKey(pIterator->m_EventID)];
        }
    }
    AddListener(delegate, nDelegateParamCount, bDelegateReturnsVoid, m_EventListenerMap[i], nPriority, pszName);
}

template <typename T>
void CEventDispatcher_Identified<T>::UnregisterListener(const CUtlAbstractDelegate& delegate, EventID_t eventID) {
    if (!eventID)
        return;

    CAutoLockT<CThreadFastMutex> lock(m_Lock, "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\eventdispatcher.h", 0x49a);
    unsigned int i = m_EventListenerMap.FindKey(eventID);
    if (m_EventListenerMap.IsValidIndex(i))
        RemoveListener(delegate, m_EventListenerMap[i]);
}
