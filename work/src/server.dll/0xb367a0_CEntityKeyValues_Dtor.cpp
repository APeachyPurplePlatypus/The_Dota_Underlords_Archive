// server.dll:0xb367a0, client.dll:0xa61bf0 (341 B)
// src: mac552 CEntityKeyValues::~CEntityKeyValues; public Source 2 SDK entity2/entitykeyvalues.h
#include "source2/entity_common.h"

CEntityKeyValues::~CEntityKeyValues() {
    ReleaseAllComplexKeys();
}
