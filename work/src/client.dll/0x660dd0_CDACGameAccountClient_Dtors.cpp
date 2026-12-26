// src: RTTI (.?AV?$CProtoBufSharedObject@VCSOGameAccountClient@@$0GH@@GCSDK@@, .?AVCDACGameAccountClient@@)
//      client.dll:0x660dd0 (162 B, 5ch), client.dll:0x6633d0 (162 B, 5ch)
// Linked with /GL and --protobuf-obj dac_gcmessages_common@NONE so ~CSOGameAccountClient inlines naturally.

#include "source2/client_dac_game_account.h"

GCSDK::CProtoBufSharedObject<CSOGameAccountClient, k_EGameAccountClient_SOTypeID>* NewSOAccountClient() {
    return new GCSDK::CProtoBufSharedObject<CSOGameAccountClient, k_EGameAccountClient_SOTypeID>();
}

CDACGameAccountClient* NewDACGameAccountClient() {
    return new CDACGameAccountClient();
}
