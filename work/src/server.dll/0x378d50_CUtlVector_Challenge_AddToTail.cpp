// src: RTTI .?AVCMsgPrivatePlayerState_Challenge@@ (vtable server.dll:0xe787b0);
//      server.dll:0x378d50 (CUtlVector<CMsgPrivatePlayerState_Challenge>::AddToTail, 342 B, 3 chunks);
//      inlines GrowVector + CMsgPrivatePlayerState_Challenge default ctor via LTCG.
#include "source2/tier1/utlvector.h"
#include "dac_gamemessages.pb.h"

template int CUtlVector<CMsgPrivatePlayerState_Challenge>::AddToTail();
