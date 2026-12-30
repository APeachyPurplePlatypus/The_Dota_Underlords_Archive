// src: RTTI (.?AVCVScriptGameEventListener@@, .?AVCGameEventListener@@, .?AVIGameEventListener2@@);
//      str "game_event_name", "game_event_listener";
//      disasm client.dll:0x2cc760, server.dll:0x40d390 (615 B, 3 chunks, 2-DLL twin).

#include "source2/vscript_game_event_listener.h"
#include "source2/vscript/script_scope.h"

void KeyValuesToScriptTable(KeyValues* pKeyValues, IScriptVM* pVM, HSCRIPT hTable); // src: client.dll:0x2f68b0, server.dll:0x436a30; guess: name

void CVScriptGameEventListener::FireGameEvent(IGameEvent* pEvent) {
    int idx = m_Listeners.FindKey(pEvent->GetID());
    if (idx == m_Listeners.InvalidIndex())
        return;

    ListenerList_t* pList = m_Listeners.Element(idx);
    if (pList->Count() == 0)
        return;

    CVariant table;
    KeyValues* pKV = static_cast<KeyValues*>(pEvent->GetDataKeys());
    IScriptVM* pVM = g_pScriptVM;
    pVM->CreateTable(table);
    if (table.m_pData && pKV) {
        KeyValuesToScriptTable(pKV, pVM, static_cast<HSCRIPT>(table.m_pData));
    }

    g_pScriptVM->SetValue(static_cast<HSCRIPT>(table.m_pData), "game_event_name", pEvent->GetName());

    for (int i = 0; i < pList->Count(); ++i) {
        CVariant retVal;
        VScriptGameEventListenerEntry_t& entry = (*pList)[i];
        g_pScriptVM->SetValue(static_cast<HSCRIPT>(table.m_pData), "game_event_listener", CVariant(entry.m_nListenerID));
        g_pScriptVM->ExecuteFunction(entry.m_hCallback, &table, 1, &retVal, entry.m_hContext, true);
    }

    g_pScriptVM->ReleaseValue(table);
}
