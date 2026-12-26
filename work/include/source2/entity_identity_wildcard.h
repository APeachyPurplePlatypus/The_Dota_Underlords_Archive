#pragma once
// Name test of an entity identity, with wildcards and the procedural "!name" lookup.
// src: server.dll:0xb159c0 / client.dll:0xa6ab50 (103 B x2), defined in work/src/tus/gcsdk_rr2_helpers_p22.cpp

#include "source2/tier1_containers.h"

class CEntityIdentityWildcard : public CEntityIdentity {
public:
    bool BMatchesName(const char* pszPattern) const; // 103 B x2
};
static_assert(sizeof(CEntityIdentityWildcard) == sizeof(CEntityIdentity), "CEntityIdentityWildcard size");
