// The account's synchronised values: the one storage object, its functions and the tree functions of its map. The link step
// folds the object into them, so they are recorded as a link-time group (client_account_sync_storage.group.json).
//   client.dll:0x640560  CClientAccountSyncStorage::SetValue (510 B)
//   client.dll:0x641350  console command account_sync_storage_set_max (135 B)
//   client.dll:0x6413e0  console command account_sync_storage_set_bit (229 B)
//   client.dll:0x6653f0  CUtlRBTree::InsertRebalance (561 B)
//   client.dll:0x665630  CUtlRBTree::RotateLeft (325 B)
//   client.dll:0x665780  CUtlRBTree::RotateRight (326 B)
// Real neighbours that do not match yet, without rows from this file:
//   client.dll:0x166110  CDAC_UI_Hud_Tutorial::OnTutorialFinished, a caller of SetValue (276 B). Open: the shipped code computes
//     the new value in ax and copies it to r8d before the comparison, this link computes it in r8w.
//   client.dll:0x665140  CUtlRBTree::NewNode (658 B); recorded in batch13_rbtree_global_newnode.cpp with another layout of the key
// src: see source2/client_account_sync_storage.h; the registrations client.dll:0x339d6, 0x33a26 (names and help texts of the
//      commands); str "ShowTutorialHUD" (client.dll:0x1661e0). guess: the names of the two command functions
#include "../client.dll/include/cdac_ui_hud_tutorial.h"
#define ACCOUNT_SYNC_STORAGE_DEFINED_IN_THIS_FILE
#include "source2/client_account_sync_storage.h"
#include "source2/tier1/utlrbtree_insert.h"

static CClientAccountSyncStorage g_AccountSyncStorage; // client.dll:0x10ae9b0

extern int32_t g_nClientOverlayPhase; // src: client.dll:0x115a360
extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);
extern "C" __declspec(dllimport) int V_atoi(const char* pszString); // src: imp tier0.dll

// src: public SDK tier1/utlmap.h Insert
int CClientAccountSyncStorage::CValueMap::Insert(const AccountSyncID_t& key, const Value_t& insert) {
    Node_t node;
    node.key = key;
    node.elem = insert;
    return m_Tree.InsertAllowDuplicates(node);
}

// client.dll:0x640560
void CClientAccountSyncStorage::SetValue(AccountSyncID_t nID, uint16_t unValue) {
    int i = m_mapValues.FindKey(nID);
    if (i == m_mapValues.InvalidIndex()) {
        Value_t value = { unValue, 0 };
        m_mapValues.Insert(nID, value);
        m_bLocalChanged = true;
        m_bSyncPending = true;
        return;
    }

    uint16_t unSynced = m_mapValues[i].m_unSynced;
    if (const AccountSyncDefinition_t* pDefinition = FindAccountSyncDefinition(nID)) {
        if (pDefinition->m_nMergeRule == AccountSyncDefinition_t::MERGE_BITS)
            unValue |= unSynced;
        else
            unValue = unValue > unSynced ? unValue : unSynced;
    }
    if (unValue != m_mapValues[i].m_unLocal) {
        m_mapValues[i].m_unLocal = unValue;
        m_bLocalChanged = true;
        if (unValue != m_mapValues[i].m_unSynced)
            m_bSyncPending = true;
    }
}

// client.dll:0x166110
bool CDAC_UI_Hud_Tutorial::OnTutorialFinished() {
    if (g_nClientOverlayPhase == 2)
        g_AccountSyncStorage.SetBit(g_unAccountSyncTutorialFlags, ACCOUNT_SYNC_TUTORIAL_FINISHED_IN_PHASE_2);
    else if (g_nClientOverlayPhase == 1 || g_nClientOverlayPhase == 11)
        g_AccountSyncStorage.SetBit(g_unAccountSyncTutorialFlags, ACCOUNT_SYNC_TUTORIAL_FINISHED);

    m_pPanel->RemoveClass("ShowTutorialHUD");
    DeleteAsync(0.0f);
    return true;
}

// client.dll:0x641350, "account_sync_storage_set_max"
void AccountSyncStorageSetMax(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() < 3) {
        Msg("Provide both the ID and the value to set\n");
        return;
    }
    const char* pszID = args[1];
    int nValue = V_atoi(args[2]);
    const AccountSyncDefinition_t* pDefinition = FindAccountSyncDefinitionByText(pszID);
    if (!pDefinition || pDefinition->m_nMergeRule != AccountSyncDefinition_t::MERGE_MAX) {
        Msg("Invalid account sync storage value for ID %s\n", pszID);
        return;
    }
    g_AccountSyncStorage.SetValue(pDefinition->m_nID, nValue);
}

// client.dll:0x6413e0, "account_sync_storage_set_bit"
void AccountSyncStorageSetBit(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() < 3) {
        Msg("Provide both the ID and the value to set\n");
        return;
    }
    const char* pszID = args[1];
    uint16_t nBit = V_atoi(args[2]);
    const AccountSyncDefinition_t* pDefinition = FindAccountSyncDefinitionByText(pszID);
    if (!pDefinition || pDefinition->m_nMergeRule != AccountSyncDefinition_t::MERGE_BITS) {
        Msg("Invalid account sync storage value for ID %s\n", pszID);
        return;
    }
    uint16_t unValue = g_AccountSyncStorage.GetValue(pDefinition->m_nID);
    g_AccountSyncStorage.SetValue(pDefinition->m_nID, unValue | (1 << nBit));
}
