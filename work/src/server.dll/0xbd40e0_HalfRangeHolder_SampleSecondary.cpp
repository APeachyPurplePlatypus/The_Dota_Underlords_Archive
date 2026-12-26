// src: guess - decode secondary half-float range at +0x15c when flag bit 0x100 is set and sample random float (server.dll:0xbd40e0)
#include <stdint.h>

struct FloatRange {
    float flBase;
    float flDelta;
};

struct HalfFloatRange {
    uint16_t m_Base;
    uint16_t m_Delta;
    uint16_t m_Mode;
};

extern void DecodeHalfFloatRange(const HalfFloatRange* pSrc, FloatRange* pOut); // src: server.dll:0xbd4400
extern float SampleFloatRange(const FloatRange* pRange); // src: server.dll:0xbffe80

struct HalfRangeHolder {
    void* m_pSlots[42];
    HalfFloatRange m_Primary;     // +0x150
    HalfFloatRange m_Spare;       // +0x156
    HalfFloatRange m_Secondary;   // +0x15c
    uint16_t m_nFlags;            // +0x162

    // src: guess - sample secondary range if bit 0x100 is set, else return 0
    float SampleSecondary() const {
        if ((m_nFlags & 0x100) != 0) {
            FloatRange range;
            DecodeHalfFloatRange(&m_Secondary, &range);
            return SampleFloatRange(&range);
        }
        return 0.0f;
    }
};

float HalfRangeHolder_SampleSecondary(const HalfRangeHolder* pHolder) {
    return pHolder->SampleSecondary();
}
