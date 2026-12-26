// src: str "ShouldClientReceiveStringTableUserData called with NULL GameRules() on table %s, string %d\n"; RTTI vtable of
//      CSource2GameEntities slot 15. guess: names of the two interfaces and of the member +0x48.
#include "../../include/source2/server_gameinterface.h"

class IStringTableGameRules {
public:
    virtual void RulesSlot0(); virtual void RulesSlot1(); virtual void RulesSlot2(); virtual void RulesSlot3(); virtual void RulesSlot4();
    virtual void RulesSlot5(); virtual void RulesSlot6(); virtual void RulesSlot7(); virtual void RulesSlot8(); virtual void RulesSlot9();
    virtual void RulesSlot10(); virtual void RulesSlot11(); virtual void RulesSlot12(); virtual void RulesSlot13(); virtual void RulesSlot14();
    virtual void RulesSlot15(); virtual void RulesSlot16(); virtual void RulesSlot17(); virtual void RulesSlot18(); virtual void RulesSlot19();
    virtual void RulesSlot20(); virtual void RulesSlot21(); virtual void RulesSlot22(); virtual void RulesSlot23(); virtual void RulesSlot24();
    virtual void RulesSlot25(); virtual void RulesSlot26(); virtual void RulesSlot27(); virtual void RulesSlot28(); virtual void RulesSlot29();
    virtual void RulesSlot30(); virtual void RulesSlot31(); virtual void RulesSlot32(); virtual void RulesSlot33(); virtual void RulesSlot34();
    virtual void RulesSlot35(); virtual void RulesSlot36(); virtual void RulesSlot37(); virtual void RulesSlot38(); virtual void RulesSlot39();
    virtual void RulesSlot40(); virtual void RulesSlot41(); virtual void RulesSlot42(); virtual void RulesSlot43(); virtual void RulesSlot44();
    virtual void RulesSlot45(); virtual void RulesSlot46(); virtual void RulesSlot47(); virtual void RulesSlot48(); virtual void RulesSlot49();
    virtual void RulesSlot50(); virtual void RulesSlot51(); virtual void RulesSlot52(); virtual void RulesSlot53(); virtual void RulesSlot54();
    virtual void RulesSlot55(); virtual void RulesSlot56(); virtual void RulesSlot57(); virtual void RulesSlot58(); virtual void RulesSlot59();
    virtual void RulesSlot60(); virtual void RulesSlot61(); virtual void RulesSlot62(); virtual void RulesSlot63(); virtual void RulesSlot64();
    virtual void RulesSlot65(); virtual void RulesSlot66(); virtual void RulesSlot67(); virtual void RulesSlot68(); virtual void RulesSlot69();
    virtual void RulesSlot70(); virtual void RulesSlot71(); virtual void RulesSlot72(); virtual void RulesSlot73(); virtual void RulesSlot74();
    virtual void RulesSlot75(); virtual void RulesSlot76(); virtual void RulesSlot77(); virtual void RulesSlot78(); virtual void RulesSlot79();
    virtual void RulesSlot80(); virtual void RulesSlot81(); virtual void RulesSlot82(); virtual void RulesSlot83(); virtual void RulesSlot84();
    virtual void RulesSlot85(); virtual void RulesSlot86(); virtual void RulesSlot87(); virtual void RulesSlot88(); virtual void RulesSlot89();
    virtual void RulesSlot90(); virtual void RulesSlot91(); virtual void RulesSlot92(); virtual void RulesSlot93(); virtual void RulesSlot94();
    virtual void RulesSlot95(); virtual void RulesSlot96(); virtual void RulesSlot97(); virtual void RulesSlot98(); virtual void RulesSlot99();
    virtual void RulesSlot100(); virtual void RulesSlot101(); virtual void RulesSlot102(); virtual void RulesSlot103(); virtual void RulesSlot104();
    virtual void RulesSlot105(); virtual void RulesSlot106(); virtual void RulesSlot107(); virtual void RulesSlot108(); virtual void RulesSlot109();
    virtual void RulesSlot110(); virtual void RulesSlot111(); virtual void RulesSlot112(); virtual void RulesSlot113(); virtual void RulesSlot114();
    virtual void RulesSlot115(); virtual void RulesSlot116(); virtual void RulesSlot117(); virtual void RulesSlot118(); virtual void RulesSlot119();
    virtual void RulesSlot120(); virtual void RulesSlot121(); virtual void RulesSlot122(); virtual void RulesSlot123(); virtual void RulesSlot124();
    virtual void RulesSlot125(); virtual void RulesSlot126(); virtual void RulesSlot127(); virtual void RulesSlot128(); virtual void RulesSlot129();
    virtual void RulesSlot130(); virtual void RulesSlot131(); virtual void RulesSlot132(); virtual void RulesSlot133(); virtual void RulesSlot134();
    virtual void RulesSlot135(); virtual void RulesSlot136(); virtual void RulesSlot137(); virtual void RulesSlot138(); virtual void RulesSlot139();
    virtual void RulesSlot140(); virtual void RulesSlot141(); virtual void RulesSlot142(); virtual void RulesSlot143(); virtual void RulesSlot144();
    virtual void RulesSlot145(); virtual void RulesSlot146(); virtual void RulesSlot147(); virtual void RulesSlot148(); virtual void RulesSlot149();
    virtual bool ShouldClientReceiveStringTableUserData(int nClient, const INetworkStringTableName* pTable, int nStringIndex); // slot 150 (+0x4b0)
};
extern IStringTableGameRules* g_pStringTableGameRules; // src: server.dll:0x12b5fc0

class IStringTableServerState {
public:
    virtual void StateSlot0(); virtual void StateSlot1(); virtual void StateSlot2(); virtual void StateSlot3(); virtual void StateSlot4();
    virtual bool IsLoading(); // slot 5 (+0x28)
};
extern IStringTableServerState* g_pStringTableServerState; // src: server.dll:0x12b3878

// server.dll:0x84d9a0
bool CSource2GameEntities::ShouldClientReceiveStringTableUserData(const INetworkStringTableName* pTable, int nStringIndex, const CCheckTransmitInfoView* pInfo) {
    if (!g_pStringTableGameRules) {
        if (!g_pStringTableServerState || !g_pStringTableServerState->IsLoading()) {
            if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT))
                LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT, "ShouldClientReceiveStringTableUserData called with NULL GameRules() on table %s, string %d\n", pTable->GetTableName(), nStringIndex);
        }
        return true;
    }
    return g_pStringTableGameRules->ShouldClientReceiveStringTableUserData(pInfo->m_nClient, pTable, nStringIndex);
}
