// The map of the played responses of one concept: RemoveAll (server.dll:0x3765d0, client.dll:0x6d5ce0, 371 B)
// src: see source2/dac_speech.h; called for the 17 maps by the destructors of the client's CDAC_Speech (client.dll:0x6cd8de) and of the
//      server's (server.dll:0x333d2e, the same array of 17 maps of 0x58 bytes)
#include "source2/dac_speech.h"

template void CUtlHashMapLarge<int, CDAC_Speech::ConceptHistoryList_t>::RemoveAll();
