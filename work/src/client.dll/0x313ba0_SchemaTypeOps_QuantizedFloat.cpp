// src: client.dll:0x313ba0 (392 B) - schema class ops with 3 CNetworkedQuantizedFloat fields
#include <stddef.h>
#include <stdint.h>
#include <new>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

extern void SizedDelete(void* pMem, size_t nBytes); // src: client.dll:0xacbeb0
extern void* GetSchemaTypeInfo(void* pTypeDesc); // src: client.dll:0xbf59d0
extern uint8_t g_SchemaType_313ba0; // src: client.dll:0x1072090

struct QuantizedFloatEncoder_t {
    float m_flMin; // +0x00
    float m_flMax; // +0x04
};

extern "C" __declspec(dllimport) QuantizedFloatEncoder_t* GetQuantizedFloatEncoderByIndex(uint16_t nIndex); // src: imp:vstdlib.dll!GetQuantizedFloatEncoderByIndex

struct CNetworkedQuantizedFloat {
    float m_flValue;       // +0x00
    uint32_t m_u04;        // +0x04
    uint32_t m_u08;        // +0x08
    uint32_t m_u0c;        // +0x0c
    uint16_t m_nEncoder;   // +0x10
    uint16_t m_u12;        // +0x12
    uint32_t m_u14;        // +0x14

    CNetworkedQuantizedFloat& operator=(const CNetworkedQuantizedFloat& other) {
        const QuantizedFloatEncoder_t* pEnc = GetQuantizedFloatEncoderByIndex(m_nEncoder);
        const float& val = other.m_flValue;
        const float& minVal = pEnc->m_flMin;
        const float& maxVal = pEnc->m_flMax;
        if (val > maxVal) m_flValue = maxVal;
        else if (val < minVal) m_flValue = minVal;
        else m_flValue = val;
        return *this;
    }
};
static_assert(sizeof(CNetworkedQuantizedFloat) == 0x18, "CNetworkedQuantizedFloat");

struct QuantizedOpsTarget_t {
    uint32_t m_u00;
    uint32_t m_u04;
    uint32_t m_u08;
    uint32_t m_u0c;
    uint64_t m_q10;
    uint16_t m_w18;
    uint16_t m_w1a;
    uint16_t m_w1c;
    uint16_t m_w1e;
    CNetworkedQuantizedFloat m_qf20;
    CNetworkedQuantizedFloat m_qf38;
    CNetworkedQuantizedFloat m_qf50;

    QuantizedOpsTarget_t(); // src: client.dll:0x7a22c0

    QuantizedOpsTarget_t& operator=(const QuantizedOpsTarget_t& other) {
        m_u00 = other.m_u00;
        m_u04 = other.m_u04;
        m_u08 = other.m_u08;
        m_q10 = other.m_q10;
        m_w18 = other.m_w18;
        m_w1a = other.m_w1a;
        m_w1c = other.m_w1c;
        m_w1e = other.m_w1e;
        m_qf20 = other.m_qf20;
        m_qf38 = other.m_qf38;
        m_qf50 = other.m_qf50;
        return *this;
    }
};
static_assert(sizeof(QuantizedOpsTarget_t) == 0x68, "QuantizedOpsTarget_t");

// src: guess - schema class ops handler for 0x68-byte struct with 3 quantized floats
void* SchemaTypeOps_313ba0(int nOp, QuantizedOpsTarget_t* pDst, const QuantizedOpsTarget_t* pSrc) {
    switch (nOp) {
    case 1:
        *pDst = *pSrc;
        return pDst;
    case 2: {
        void* pMem = g_pMemAlloc->Alloc(sizeof(QuantizedOpsTarget_t));
        if (pMem) {
            return new (pMem) QuantizedOpsTarget_t();
        }
        return nullptr;
    }
    case 3:
        SizedDelete(pDst, sizeof(QuantizedOpsTarget_t));
        return reinterpret_cast<void*>(1);
    case 4:
        return new (pDst) QuantizedOpsTarget_t();
    case 5:
        return reinterpret_cast<void*>(1);
    case 6:
        return GetSchemaTypeInfo(&g_SchemaType_313ba0);
    default:
        return nullptr;
    }
}