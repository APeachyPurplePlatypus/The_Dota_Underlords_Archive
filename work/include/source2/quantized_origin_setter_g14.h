#pragma once
// src: schema (work/schemas/{server,client}.dll.json: CNetworkOriginCellCoordQuantizedVector 104 B,
//              m_vecX +0x20, m_vecY +0x38, m_vecZ +0x50, already defined in frozen source2/client_entities.h);
//      imp:vstdlib.dll!GetQuantizedFloatEncoderByIndex;
//      disasm server.dll:0x7687e0, 0x768a80, 0x768d20 & client.dll:0x71bb00, 0x71bbe0, 0x71bcc0 (87 B x6, exact-refs);
//      reads frozen source2/client_entities.h read-only.
// Canonical Source 2 CNetworkOriginCellCoordQuantizedVector component setter header.

#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/networked_quantized_float.h"

// CQuantizedFloatRange and the encoder lookup import: networked_quantized_float.h

struct CQuantizedFloatSlot {
    float m_flValue;          // +0x00
    uint16_t m_nBitCount;     // +0x04
    uint16_t m_nEncodeFlags;  // +0x06
    float m_flMinValue;       // +0x08
    float m_flMaxValue;       // +0x0c
    uint16_t m_nEncoderIndex; // +0x10
    uint16_t m_nFlags;        // +0x12
    float m_flHighValue;      // +0x14
};
static_assert(sizeof(CQuantizedFloatSlot) == 24, "CQuantizedFloatSlot size");

class COriginCellCoordQuantizedSetter {
public:
    void* m_pOwner;                                      // +0x00
    CNetworkOriginCellCoordQuantizedVector* m_pTarget;   // +0x08

    int SetVecZ(void* pUnused, const float* pValue); // src: server.dll:0x7687e0, client.dll:0x71bb00 (87 B x2, exact-refs)
    int SetVecY(void* pUnused, const float* pValue); // src: server.dll:0x768a80, client.dll:0x71bbe0 (87 B x2, exact-refs)
    int SetVecX(void* pUnused, const float* pValue); // src: server.dll:0x768d20, client.dll:0x71bcc0 (87 B x2, exact-refs)
};
static_assert(offsetof(COriginCellCoordQuantizedSetter, m_pTarget) == 0x08, "m_pTarget offset");
