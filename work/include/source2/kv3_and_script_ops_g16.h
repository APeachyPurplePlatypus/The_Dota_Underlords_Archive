#pragma once
// src: disasm server.dll / client.dll KeyValues3 scalar setters (exact-refs):
//      KeyValues3ScalarOps::SetInt64: S:0xc74a0/C:0x12e370 (66 B x2, exact-refs)
//      KeyValues3ScalarOps::SetBool:  S:0xc74f0/C:0x6b8ce0 (66 B x2, exact-refs)
//      KeyValues3ScalarOps::SetInt:   S:0xc7540/C:0x5bc360 (66 B x2, exact-refs)
//      reuses frozen tier1/kv3.h read-only (0 shadow structs, 0 ODR).
// Canonical Source 2 KeyValues3 scalar setters header.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

struct KeyValues3ScalarOps : public KeyValues3 {
    void SetInt64(int64_t nVal);
    void SetBool(bool bVal);
    void SetInt(int32_t nVal);
};
static_assert(sizeof(KeyValues3ScalarOps) == sizeof(KeyValues3), "KeyValues3ScalarOps size");
