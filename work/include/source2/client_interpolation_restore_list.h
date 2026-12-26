#pragma once
// The list for restoring the last simulation values of interpolated entities, worked off by several threads. The entries are sorted by the
// depth of the entity in the hierarchy; the entries of one depth start after all of the depth before are finished.
// src: client.dll:0x7c8b60, 0x7c8aa0, 0x7e3a30 (job name "CRestoreLastSimulationValuesForInterpolationList_ParallelProcess").
//      guess: all other names.
#include <intrin.h>
#include <stdint.h>
#include "source2/client_entities.h"
#include "source2/tier0_threadtools.h"

// src: public Source SDK 2013 public/tier0/threadtools.h CInterlockedPtr
template <typename T>
class CInterlockedPtr {
public:
    CInterlockedPtr() : m_value(0) {}
    CInterlockedPtr(T* value) : m_value(value) {}

    operator T*() const { return m_value; }

    // volatile: parameter type of the intrinsic
    T* operator++(int) { return reinterpret_cast<T*>(_InterlockedExchangeAdd64(reinterpret_cast<int64_t volatile*>(&m_value), sizeof(T))); }

    T* operator=(T* newValue) {
        // volatile: parameter type of the intrinsic
        _InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&m_value), newValue);
        return newValue;
    }

    bool AssignIf(T* conditionValue, T* newValue) {
        // volatile: parameter type of the intrinsic
        return _InterlockedCompareExchangePointer(reinterpret_cast<void* volatile*>(&m_value), newValue, conditionValue) == conditionValue;
    }

private:
    // volatile: public SDK CInterlockedPtr::m_value
    T* volatile m_value;
};

// src: public Source SDK, the base of CThreadEvent. tier0_threadtools.h declares CThreadEvent without it.
class CThreadSyncObject {
public:
    __declspec(dllimport) bool Wait(uint32_t nTimeoutMs = 0xffffffff); // src: imp:tier0.dll!?Wait@CThreadSyncObject@@QEAA_NI@Z
};

inline CThreadSyncObject& AsSyncObject(CThreadEvent& event) { return reinterpret_cast<CThreadSyncObject&>(event); }

class CRestoreLastSimulationValuesForInterpolationList {
public:
    struct Entry_t {
        C_BaseEntity* m_pEntity; // +0x00
        int32_t m_nParam08;      // +0x08 second argument of client.dll:0x7c70a0
        int32_t m_nParam0C;      // +0x0c third argument of client.dll:0x7c70a0
        uint64_t m_nUnread10;    // +0x10 not read here

        int GetDepth() const { return static_cast<uint8_t>(m_pEntity->m_CBodyComponent->m_pSceneNode->m_nHierarchicalDepth); }
    };
    static_assert(sizeof(Entry_t) == 0x18, "Entry_t size");

    struct Depth_t {
        CInterlockedPtr<Entry_t> m_pFirst; // +0x00
        CInterlockedIntT<int> m_nFinished; // +0x08
        CThreadEvent m_Ready;              // +0x10 set when the depth before is finished
    };
    static_assert(sizeof(Depth_t) == 0x20, "Depth_t size");

    void ParallelProcess();           // client.dll:0x7c8b60
    void OnDepthFinished(int nDepth); // client.dll:0x7c8aa0, wakes the threads that wait for the next depth

private:
    CInterlockedPtr<Entry_t> m_pNext; // +0x00
    Entry_t* m_pEnd;                  // +0x08
    Depth_t* m_pDepths;               // +0x10
    int32_t m_nDepths;                // +0x18
    int32_t m_nFirstDepth;            // +0x1c
    int32_t m_nLastDepth;             // +0x20
};
