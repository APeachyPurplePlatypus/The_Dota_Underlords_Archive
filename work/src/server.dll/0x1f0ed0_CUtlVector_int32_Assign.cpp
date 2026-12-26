// src: public SDK tier1/utlvector.h CUtlVector::operator=. Element type: the only caller, server.dll:0x1cc5d0, copies the vector at
//      +0x30 of DAC_BotDifficulty_t with it (0x1cc656) and goes on with the copy as a vector of 4 byte bot personality ids.
//      host.dll:0x1db620 is the same function there: the copy of a DAC_BotDifficulty_t calls it for the vectors at +0x18 and
//      +0x30 (0x1d80d3..0x1d80ec). guess: signed
#include "source2/tier1/utlvector.h"

// server.dll:0x1f0ed0 (279 B)
template CUtlVector<int32_t>& CUtlVector<int32_t>::operator=(const CUtlVector<int32_t>&);
