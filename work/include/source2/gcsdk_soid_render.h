#pragma once

#include <stdint.h>
#include "source2/tier1/utldefops.h"
#include "source2/tier1/utlmap.h"

namespace GCSDK {

// src: guess - client.dll:0xa9a300 reads the name, Steam ID flag and renderer
// from offsets 16, 24 and 32 of each 40-byte map node.
using SOIDRenderFn = void (*)(uint64_t id, char* buffer);

struct SOIDTypeInfo {
    const char* name;
    bool useSteamID;
    SOIDRenderFn render;
};

using SOIDTypeMap = CUtlMap<int, SOIDTypeInfo>;

} // namespace GCSDK
