// src: RTTI - server.dll:0x366c50, CTalentFactory<CGiveItemTalent>, talent vtable 0xde5778
#include "source2/server_dac_talent_factory.h"

static_assert(sizeof(CGiveItemTalent) == 0x68, "Give item talent size");
template class CTalentFactory<CGiveItemTalent>;
