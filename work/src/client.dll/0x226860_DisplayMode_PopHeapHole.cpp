// src: disasm client.dll:0x226860 (521 B, std::_Pop_heap_hole_by_index) &
//      client.dll:0x225ad0 (496 B, 4-chunk CHAININFO, std::_Insertion_sort_unchecked)
//      on 28-byte RenderDisplayMode_t, adjacent to CDAC_UI_Settings_Panel::FindAspectMatches (0x225870).
// guess: struct field names and comparator name RenderDisplayModeCompare.
#include <algorithm>
#include <cstddef>
#include <cstdint>

struct RenderDisplayMode_t {
    int32_t m_nDisplayIndex;           // +0x00
    int32_t m_nWidth;                  // +0x04
    int32_t m_nHeight;                 // +0x08
    int32_t m_nFormat;                 // +0x0c
    int32_t m_nRefreshRateNumerator;   // +0x10
    int32_t m_nRefreshRateDenominator; // +0x14
    int32_t m_nScaling;                // +0x18

    float GetRefreshRate() const {
        if (m_nRefreshRateDenominator != 0) {
            return static_cast<float>(m_nRefreshRateNumerator) / static_cast<float>(m_nRefreshRateDenominator);
        }
        return static_cast<float>(m_nRefreshRateNumerator);
    }
};
static_assert(sizeof(RenderDisplayMode_t) == 0x1c, "RenderDisplayMode_t size");

struct RenderDisplayModeCompare {
    bool operator()(const RenderDisplayMode_t& a, const RenderDisplayMode_t& b) const {
        if (a.m_nWidth == b.m_nWidth) {
            if (a.m_nHeight == b.m_nHeight) {
                return a.GetRefreshRate() > b.GetRefreshRate();
            }
            return a.m_nHeight < b.m_nHeight;
        }
        return a.m_nWidth > b.m_nWidth;
    }
};

void SortRenderDisplayModes(RenderDisplayMode_t* pFirst, RenderDisplayMode_t* pLast) {
    std::sort(pFirst, pLast, RenderDisplayModeCompare());
}
