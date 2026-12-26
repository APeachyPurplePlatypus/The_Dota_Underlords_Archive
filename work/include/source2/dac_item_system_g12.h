#pragma once
// src: RTTI (.?AVCDACItemSystem@@ in server.dll & client.dll);
//      disasm server.dll:0x9c0aa0 / client.dll:0x919070 (301 B, 7 ch x2);
//      reads frozen source2/tier1/utlvector.h read-only.
// Canonical Source 2 CDACItemSystem header.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

extern CUtlVector<void*> g_vecDACItemSystemListeners; // src: server.dll:0x1288e18, client.dll:0x115fd68

class CDACItemSystem {
public:
    void RequestReservedItemDefinitionList(); // src: str client.dll:0xe44cf8
    void RegisterListener(void* pListener); // src: server.dll:0x9c0aa0, client.dll:0x919070 (301 B, 7 ch x2)
};

// src: guess - request body at client.dll:0x6b8e70, called by slot 7.
void RequestReservedItemDefinitions();
