#pragma once
// src: str "CPrerequisitDescriptionHelper" in host.dll:0x1e4d20 / server.dll:0x421d40 / client.dll:0x2f7450;
//      CUtlDict<CPrerequisitDescriptionHelper::Analysis_t, int> node size 0x28 B (0x18 B tree header + 0x08 B key + 0x10 B Analysis_t).

#include <stddef.h>
#include <stdint.h>

#include "tier1/utlstring.h"

class CPrerequisitDescriptionHelper {
public:
    struct Analysis_t {
        int32_t m_nCount;     // +0x00; guess: name
        CUtlString m_sSample; // +0x08; guess: name
    };
};
static_assert(sizeof(CPrerequisitDescriptionHelper::Analysis_t) == 0x10, "CPrerequisitDescriptionHelper::Analysis_t size");
