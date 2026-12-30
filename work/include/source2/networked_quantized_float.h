#pragma once
// src: imp:vstdlib.dll!FindOrCreateQuantizedFloatEncoder, imp:vstdlib.dll!GetQuantizedFloatEncoderByIndex;
//      str "CNetworkedQuantizedFloat" (registered as FindType_Atomic(.., 0x18, 8) by the schema class ops
//      client.dll:0x2f9f00 / server.dll:0x426c50).
// A float that is networked through a shared quantizing encoder (bit count, flags and range registered by name) and is
// kept inside the encoder's range.
// Layout and behaviour from the constructors that expand it (server.dll:0x44ca80 CNetworkVelocityVector: three times
// `value = 0; encoder = 0xffff; flag = 0; name = "m_vecX"; encoder = FindOrCreateQuantizedFloatEncoder(true, name, bits,
// flags, low, high); value = clamp(value)`) and from the assignments (schema class ops server.dll:0x44c910 op 1: only
// the value is copied, clamped to the range of the DESTINATION's encoder; the source value is read after the lookup).
#include <stdint.h>

// The head of the encoder object the lookup returns: the range it can represent.
struct CQuantizedFloatRange {
    float m_flLow;  // +0x00
    float m_flHigh; // +0x04
};
static_assert(sizeof(CQuantizedFloatRange) == 8, "CQuantizedFloatRange size");

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

// The encoder as QuantizeInPlace uses it (server.dll:0x722160). guess: member and method names.
struct CQuantizedFloatEncoder : public CQuantizedFloatRange {
    enum { EXACT_LOW = 1 << 0, EXACT_HIGH = 1 << 1, EXACT_ZERO = 1 << 2, NUM_EXACT_VALUES = 3 };

    float GetExactValue(int nFlag) const {
        if (nFlag & EXACT_LOW) {
            return m_flLow;
        }
        if (nFlag & EXACT_HIGH) {
            return m_flHigh;
        }
        return 0.0f;
    }

    // The value after a round trip through the encoding; a value outside the range is reported and clamped.
    // The scaled steps go through the result (server.dll:0x722279 stores the fraction before the range is read again).
    void Quantize(const char* pszField, float flValue, float& flResult) const {
        if (m_bUnscaled) {
            flResult = flValue;
            return;
        }
        if (flValue < m_flLow) {
            if (!m_bClampLowSilently) {
                Warning("Field %s tried to quantize an out-of-range value (%f, range is %f->%f), clamping.\n", pszField, flValue, m_flLow, m_flHigh);
            }
            flResult = m_flLow;
            return;
        }
        if (flValue > m_flHigh) {
            if (!m_bClampHighSilently) {
                Warning("Field %s tried to quantize an out-of-range value (%f, range is %f->%f) clamping.\n", pszField, flValue, m_flLow, m_flHigh);
            }
            flResult = m_flHigh;
            return;
        }
        for (int i = 0; i < NUM_EXACT_VALUES; i++) {
            if (m_nExactValues & (1 << i)) {
                float flExact = GetExactValue(1 << i);
                if (flValue == flExact) {
                    flResult = flExact;
                    return;
                }
            }
        }
        flResult = static_cast<uint32_t>((flValue - m_flLow) * m_flEncodeScale) * m_flDecodeScale;
        flResult = m_flLow + (m_flHigh - m_flLow) * flResult;
    }

    float m_flEncodeScale;            // +0x08 range to integer steps
    float m_flDecodeScale;            // +0x0c integer steps to 0..1
    uint8_t m_unk10[5];               // +0x10 not read by the functions known so far
    uint8_t m_bClampHighSilently : 1; // +0x15
    uint8_t m_bClampLowSilently : 1;
    uint8_t m_unk15_2 : 2;
    uint8_t m_nExactValues : 4;       // EXACT_ flags
    uint8_t m_bUnscaled : 1;          // +0x16
};

// The index is 16 bits wide: the constructors store the registration result from ax and pass its zero extension on
// (server.dll:0x44cafe `movzx ecx,ax; mov [rbx+0x28],ax`).
extern "C" __declspec(dllimport) const CQuantizedFloatRange* GetQuantizedFloatEncoderByIndex(uint16_t nIndex);
// guess: parameter names; the first argument is always true at the expanded call sites.
extern "C" __declspec(dllimport) uint16_t FindOrCreateQuantizedFloatEncoder(bool bCreate, const char* pszName, int nBits,
                                                                            int nFlags, float flLow, float flHigh);

struct CNetworkedQuantizedFloat {
    // src: server.dll:0x772210 (CUtlVectorFixedGrowable<CNetworkedQuantizedFloat, 16>::InsertMultipleBefore)
    CNetworkedQuantizedFloat() : m_flValue(0.0f), m_pszName(nullptr), m_nEncoder(0xffff), m_bRegistered(false) {}

    CNetworkedQuantizedFloat(const CNetworkedQuantizedFloat& other)
        : m_pszName(other.m_pszName), m_nEncoder(other.m_nEncoder), m_bRegistered(other.m_bRegistered) {
        m_flValue = other.m_flValue;
    }

    // The constructor registers (or finds) the encoder by name and brings the initial value into its range. Stores in
    // shipped order: value, encoder index, flag, then the name (server.dll:0x44ca80).
    CNetworkedQuantizedFloat(const char* pszName, int nBits, int nFlags, float flLow, float flHigh)
        : m_flValue(0.0f), m_nEncoder(0xffff), m_bRegistered(false) {
        m_pszName = pszName;
        m_nEncoder = FindOrCreateQuantizedFloatEncoder(true, pszName, nBits, nFlags, flLow, flHigh);
        const CQuantizedFloatRange* pRange = GetQuantizedFloatEncoderByIndex(m_nEncoder);
        m_flValue = Clamp(m_flValue, pRange->m_flLow, pRange->m_flHigh);
    }

    // guess: name. The constructors keep one store behind the range test (a clamped value assigned once); the
    // assignments below store on each side of it.
    static float Clamp(float flValue, float flLow, float flHigh) {
        if (flValue > flHigh) {
            return flHigh;
        } else if (flValue < flLow) {
            return flLow;
        }
        return flValue;
    }

    void Set(const float& flValue) {
        const CQuantizedFloatRange* pRange = GetQuantizedFloatEncoderByIndex(m_nEncoder);
        if (flValue > pRange->m_flHigh) {
            m_flValue = pRange->m_flHigh;
        } else {
            m_flValue = (flValue > pRange->m_flLow) ? flValue : pRange->m_flLow;
        }
    }
    CNetworkedQuantizedFloat& operator=(const CNetworkedQuantizedFloat& src) {
        Set(src.m_flValue);
        return *this;
    }
    operator float() const { return m_flValue; }
    CNetworkedQuantizedFloat& QuantizeInPlace(); // src: str, server.dll:0x722160, client.dll:0x619ca0 (497 B)

    float m_flValue;       // +0x00
    const char* m_pszName; // +0x08 guess: name. The encoder name the constructor registers ("m_vecX", "m_flPlaybackRate", ...)
    uint16_t m_nEncoder;   // +0x10 guess: name. Index passed to GetQuantizedFloatEncoderByIndex; 0xffff before registration
    bool m_bRegistered;    // +0x12 guess: name. Cleared by every constructor; no other access seen
};
static_assert(sizeof(CNetworkedQuantizedFloat) == 0x18, "CNetworkedQuantizedFloat size");
static_assert(alignof(CNetworkedQuantizedFloat) == 8, "CNetworkedQuantizedFloat alignment");
