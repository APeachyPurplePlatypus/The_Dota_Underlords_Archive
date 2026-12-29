// src: public tier1 utlvector.h AddToTail (body in tier1/utlvector.h).
//      server.dll:0x1fb0d0 (350 B, 3 chained chunks) <- 0x1a7776;
//      appends a default-constructed CMsgMatchState_TeamInfo (vtable 0xe75320, sizeof 0x30);
//      twins host.dll:0x1bc470, client.dll:0x6d5440.
#include "dac_gamemessages.pb.h"
#include "source2/tier1/utlvector.h"

template int CUtlVector<CMsgMatchState_TeamInfo>::AddToTail();
