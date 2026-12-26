#pragma once
// The queue of the reward popups (client.dll). Named locks keep the popups back; the last lock removed shows them.
// src: str "removed reward lock '%s'", " * [lock] '%s'" (client.dll:0x6c5ac0); function-local static 0x119a260 (guard
//      0x119a250) with its construction expanded in about 30 functions, atexit stub 0xc78450, destructor 0x6c5310.
// guess: every name in this header except the lock names.
#include <stdint.h>

#include "panorama/panelptr.h"
#include "tier1/utlhashtable.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

// public SDK utlhashtable.h: a table with this value type holds keys alone (the entries of 0x6c5800 have 12 bytes).
struct empty_t {};
template <class K>
struct CUtlKeyValuePair<K, empty_t> {
    K m_Key;
};

// src: the hash of the string keys, expanded before every call of 0x6d6710 (client.dll:0x182f77, 0x6c5a00): FNV-1a with the
//      constants of the public SDK's generichash.h, then two shifts.
inline uint32_t HashStringKey(const char* psz) { // guess: name
    uint32_t nHash = 2166136261u;
    while (*psz)
        nHash = (nHash ^ static_cast<uint8_t>(*psz++)) * 16777619u;
    return (nHash ^ (nHash << 17)) + (nHash >> 21);
}

template <>
struct DefaultHashFunctor<CUtlString> {
    uint32_t operator()(const CUtlString& key) const { return HashStringKey(key.Get()); }
};

class CDACRewardPopupQueue {
public:
    CDACRewardPopupQueue() { AddLock("init"); }
    ~CDACRewardPopupQueue(); // src: client.dll:0x6c5310

    void AddLock(CUtlString sLock);                           // src: client.dll:0x6c5800
    void RemoveLock(CUtlString sLock);                        // src: client.dll:0x6c5ac0
    void RemoveLockSilently(CUtlString sLock);                // src: client.dll:0x6c59d0 (0x6c5ac0 calls it and prints)
    void ShowNextPopup();                                     // src: client.dll:0x6c5c50 (called when no lock is left)
    void QueuePopup(panorama::CPanel2D* pPopup, int nWhere);  // src: client.dll:0x6c54d0 (0: m_vecPopups, 1: m_vecLatePopups)

    bool HasLock(CUtlString sLock) const { return m_Locks.DoLookup(sLock, m_Locks.m_hash(sLock), nullptr) != -1; }

    void OnPopupClosed(); // expanded in client.dll:0x182820; guess: name

    typedef panorama::CPanelPtr<panorama::CPanel2D> PopupPtr_t;

    CUtlVector<void*> m_vecUnk00;            // +0x00 not read yet
    CUtlHashtable<CUtlString, empty_t> m_Locks; // +0x18
    CUtlVector<PopupPtr_t> m_vecPopups;      // +0x38
    CUtlVector<PopupPtr_t> m_vecLatePopups;  // +0x50
};
static_assert(sizeof(UtlHashtableEntry_t<CUtlString, empty_t>) == 0x0c, "reward lock entry size");
static_assert(sizeof(CDACRewardPopupQueue) == 0x68, "CDACRewardPopupQueue size");

inline CDACRewardPopupQueue& RewardPopupQueue() {
    static CDACRewardPopupQueue s_Queue; // src: client.dll:0x119a260
    return s_Queue;
}
