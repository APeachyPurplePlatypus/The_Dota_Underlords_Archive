#pragma once
// The printed form of a spawn group handle: "CO-<n>" for one that only the client knows, "<n>" for the others.
// src: str "CO-%u"; expanded in server.dll:0x3f7730, 0x3f78b0 and client.dll:0x2b7c20, 0x2b7da0
#include <stdint.h>

#include "tier1/utlstring.h"

enum : uint32_t {
    SPAWN_GROUP_CLIENT_ONLY_BIT = 0x80000000, // guess: name
    SPAWN_GROUP_INVALID = 0xffffffff,         // guess: name
};

inline bool IsClientOnlySpawnGroup(uint32_t hSpawnGroup) { // guess: name
    if (hSpawnGroup >= SPAWN_GROUP_CLIENT_ONLY_BIT && hSpawnGroup != SPAWN_GROUP_INVALID)
        return true;
    return false;
}

inline CUtlString SpawnGroupHandleToString(uint32_t hSpawnGroup) { // guess: name
    CUtlString sHandle;
    if (IsClientOnlySpawnGroup(hSpawnGroup))
        sHandle.Format("CO-%u", hSpawnGroup - SPAWN_GROUP_CLIENT_ONLY_BIT);
    else
        sHandle.Format("%u", hSpawnGroup);
    return sHandle;
}
