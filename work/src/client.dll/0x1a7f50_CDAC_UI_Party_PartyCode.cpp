// src: RTTI .?AVCDAC_UI_Party@@, .?AV?$CProtoBufMsg@VCMsgClientToGCPartyAction@@@GCSDK@@ (client.dll): the handlers of
//      "DACPartyOpenParty" and "DACPartyCloseParty" switch the party code on and off
#define PANORAMA_GAME_INLINE_NEW
#include "dac_gcmessages_client.pb.h"
#include "source2/client_dac_party.h"
#include "source2/gcsdk_protobufmsg.h"
#include "source2/gcsdk_p19.h"
#include "include/p8_dac_ui_party.h"

template <> GCSDK::CProtoBufMsg<CMsgClientToGCPartyAction>::CProtoBufMsg(); // src: client.dll:0x1b56f0

extern GCSDK::CGCClientSOExt g_DACGCClient; // src: client.dll:0x11570e0; guess: name

// client.dll:0x1a7f50
bool CDAC_UI_Party::OnPartyOpenParty() {
    if (const CDACParty* pParty = g_pDACParty) {
        GCSDK::CProtoBufMsg<CMsgClientToGCPartyAction> msg;
        msg.m_pBody->set_action_id(CMsgClientToGCPartyAction_EAction_k_eEnablePartyCode);
        msg.m_pBody->set_party_id(pParty->Obj().party_id());
        msg.m_pBody->set_bool_value(true);
        g_DACGCClient.BSendMessage(msg);
    }
    return true;
}

// client.dll:0x1a7ff0
bool CDAC_UI_Party::OnPartyCloseParty() {
    if (const CDACParty* pParty = g_pDACParty) {
        GCSDK::CProtoBufMsg<CMsgClientToGCPartyAction> msg;
        msg.m_pBody->set_action_id(CMsgClientToGCPartyAction_EAction_k_eEnablePartyCode);
        msg.m_pBody->set_party_id(pParty->Obj().party_id());
        msg.m_pBody->set_bool_value(false);
        g_DACGCClient.BSendMessage(msg);
    }
    return true;
}
