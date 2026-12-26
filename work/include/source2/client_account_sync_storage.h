#pragma once
// Small values of the account (bit sets and counters) that the client keeps in step with the GC.
// src: str "CClientAccountSyncStorage::ForceValue" (client.dll:0x641691); the tree type stored in NewNode (client.dll:0x665140),
//      CUtlMap<AccountSyncID_t, CClientAccountSyncStorage::Value_t, int, CDefLess<AccountSyncID_t>>; the object client.dll:0x10ae9b0
//      (root 0x10ae9c8), 0x10ae9e1 / 0x10ae9e2 (changed, to be sent); node layout and rules from SetValue (client.dll:0x640560,
//      work/notes/client.dll-0x640560.md). guess: member and function names except ForceValue.
#include <stdint.h>

#include "tier1/utlmap.h"

class AccountSyncID_t {
public:
    bool operator<(const AccountSyncID_t& other) const { return m_unValue < other.m_unValue; } // src: client.dll:0x640597

    uint16_t m_unValue;
};

// src: client.dll:0x635c70 returns it; the registration client.dll:0x662040
struct AccountSyncDefinition_t { // guess: name
    enum { MERGE_MAX = 0, MERGE_BITS = 1 }; // src: client.dll:0x641398, 0x64142b

    AccountSyncID_t m_nID;
    const char* m_pszName;
    int m_nMergeRule; // +0x10
    bool m_bLocal;    // +0x14
};
extern const AccountSyncDefinition_t* FindAccountSyncDefinition(AccountSyncID_t nID);        // src: client.dll:0x635c70
extern const AccountSyncDefinition_t* FindAccountSyncDefinitionByText(const char* pszID); // src: client.dll:0x635da0 (a number or a name)

class CClientAccountSyncStorage {
public:
    struct Value_t {
        uint16_t m_unLocal;  // +0x0 (node +0x12)
        uint16_t m_unSynced; // +0x2 (node +0x14)
    };

    class CValueMap : public CUtlMap<AccountSyncID_t, Value_t, int, CDefLess<AccountSyncID_t>> { // guess: name
    public:
        int Insert(const AccountSyncID_t& key, const Value_t& insert); // an equal key goes to the right (client.dll:0x6406da)
    };

    void SetValue(AccountSyncID_t nID, uint16_t unValue); // src: client.dll:0x640560

    uint16_t GetValue(AccountSyncID_t nID) const {
        int i = m_mapValues.FindKey(nID);
        if (i == m_mapValues.InvalidIndex())
            return 0;
        return m_mapValues[i].m_unLocal;
    }
    bool GetBit(AccountSyncID_t nID, int nBit) const { return (GetValue(nID) >> nBit) & 1; }

    // src: expanded in client.dll:0x166110
    void SetBit(AccountSyncID_t nID, int nBit) {
        int i = m_mapValues.FindKey(nID);
        if (i == m_mapValues.InvalidIndex()) {
            SetValue(nID, 1 << nBit);
            return;
        }
        uint16_t unOld = m_mapValues[i].m_unLocal;
        uint16_t unNew = unOld | (1 << nBit);
        if (unNew != unOld)
            SetValue(nID, unNew);
    }

    CValueMap m_mapValues; // +0x00
    bool m_bInitialized;   // +0x30
    bool m_bLocalChanged;  // +0x31
    bool m_bSyncPending;   // +0x32
};

#ifndef ACCOUNT_SYNC_STORAGE_DEFINED_IN_THIS_FILE
extern CClientAccountSyncStorage g_AccountSyncStorage; // src: client.dll:0x10ae9b0
#endif

// ids of the values; the bits that are known: guess, from the functions that read them
extern AccountSyncID_t g_unAccountSyncTutorialFlags; // src: client.dll:0x10aeca0 (value 1); bit 0 finished (CDAC_UI_Hud_Tutorial::OnTutorialFinished 0x166110), bit 3 claimed (0x1ba810)
extern AccountSyncID_t g_unAccountSyncIntroFlags;    // src: client.dll:0x10aeccc (value 2); bit 2 the season 1 intro was shown, bit 5 (0x17c307)
enum { ACCOUNT_SYNC_TUTORIAL_FINISHED_IN_PHASE_2 = 1, ACCOUNT_SYNC_TUTORIAL_FINISHED = 2, ACCOUNT_SYNC_TUTORIAL_CLAIMED = 3 };
enum { ACCOUNT_SYNC_INTRO_SEASON1_SHOWN = 2, ACCOUNT_SYNC_INTRO_CLOSED = 5 };
