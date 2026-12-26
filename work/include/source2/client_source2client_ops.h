#pragma once
// src: RTTI (.?AVC_BasePlayer@@ in client.dll)
//      schema (work/schemas/client.dll.json: CGameSceneNode +0x88,
//              C_BaseEntity +0x288/+0x2e4/+0x490/+0x4ca, C_BasePlayer +0x1434/+0x1440)
//      disasm client.dll:0x7dac90
// Canonical Source 2 C_BasePlayer post-data-changed method
// (reads frozen client_entities.h & client_devtest_hierarchy.h 100% read-only; 0 pad virtuals, 0 ODR).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_devtest_hierarchy.h"

class C_BasePlayerOps : public C_BasePlayer {
public:
    void OnPlayerPostDataChanged(int32_t nUpdateType); // src: client.dll:0x7dac90 (206 B)
};
