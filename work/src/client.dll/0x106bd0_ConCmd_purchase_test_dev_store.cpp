// src: str "purchase_test_dev_store" (command registered at client.dll:0x00a710, job name)
#define SOURCE2_NO_GLOBAL_DELETE // the destructor of the job calls the sized operator delete (client.dll:0xacbeb0)
#include "../../include/source2/client_command_args.h"
#include "../../include/source2/client_dac_ui_concommands.h"
#include "../../include/source2/client_dev_store_purchase.h"
#include "../../include/source2/gcsdk_job_lambda.h"
#include "../../include/source2/tier1/numstr.h"

extern uint32_t g_nRTimeCurrent; // src: client.dll:0x111b7e0

static const uint32_t k_unTestItemDef = 10089; // guess: name

bool BYieldingCheckPurchase(CDACStorePurchaseManager* pManager, uint32_t unItemDef, bool bTest); // src: client.dll:0x105530; guess: names

// client.dll:0x106bd0. Without an argument the current time serves as the number of the transaction.
void ConCmd_purchase_test_dev_store(const CCommandContext& context, const CCommand& args) {
    const CUtlString strTxnID(args.ArgC() < 2 ? CNumStr(g_nRTimeCurrent).String() : args.Arg(1));
    GCSDK::StartLambdaJob("purchase_test_dev_store", [strTxnID] {
        const char* pszTxnID = strTxnID.Get();
        if (BYieldingCheckPurchase(GetDACStorePurchaseManager(), k_unTestItemDef, true)) {
            DevStoreQueuedPurchase_t purchase;
            purchase.m_unItemDef = k_unTestItemDef;
            purchase.m_unQuantity = 1;
            purchase.m_sTxnID = pszTxnID;
            ProcessQueuedDevStorePurchase(purchase);
        }
    });
}
