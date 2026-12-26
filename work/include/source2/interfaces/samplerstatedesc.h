#pragma once
// The description from which the render device makes a sampler state (slot 31 of RenderDevice003).
// src: disasm client.dll:0x75d8cf and 0x81a39e (default value 03 03 1c00 01c0 ffff). guess: names and the division into fields; the fields
//      that are written together keep the widths of the masks.
#include <stdint.h>

struct RenderSamplerState_t; // guess: name (used by pointer)

// The three words after the filter. That they form a structure of their own follows from the constructor, which clears them together
// (client.dll:0x75d7e4).
struct SamplerAddressSettings_t {
    uint16_t m_nMipLodSettings;   // +0x00
    uint16_t m_nAddressModeU : 3; // +0x02
    uint16_t m_nAddressModeV : 3;
    uint16_t m_nAddressModeW : 3;
    uint16_t m_nReserved : 7;
    uint16_t m_nMinLod : 8;       // +0x04
    uint16_t m_nMaxLod : 8;
};
static_assert(sizeof(SamplerAddressSettings_t) == 6, "SamplerAddressSettings_t size");

class CSamplerStateDesc {
public:
    CSamplerStateDesc() : m_nFilterMode(0), m_nFilterFlags(0), m_nAnisotropy(0), m_Address() {}
    CSamplerStateDesc(uint8_t nFilterMode, uint8_t nAnisotropy, uint16_t nMipLodSettings, uint16_t nAddressModeW, uint8_t nMinLod, uint8_t nMaxLod)
        : m_nFilterMode(nFilterMode), m_nFilterFlags(0), m_nAnisotropy(nAnisotropy),
          m_Address{nMipLodSettings, 0, 0, nAddressModeW, 0, nMinLod, nMaxLod} {}

    void SetToDefault() {
        static const CSamplerStateDesc s_Default(3, 3, 0x1c00, 7, 0xff, 0xff); // src: client.dll:0x118dab0
        *this = s_Default;
    }

    uint8_t m_nFilterMode : 2;          // +0x00
    uint8_t m_nFilterFlags : 6;
    uint8_t m_nAnisotropy;              // +0x01
    SamplerAddressSettings_t m_Address; // +0x02
};
static_assert(sizeof(CSamplerStateDesc) == 8, "CSamplerStateDesc size");
