// src: guess - scale render/layer geometry entries by (flScaleX, flScaleY) (client.dll:0xb53220, 418 B)
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)
#include <stddef.h>
#include <stdint.h>

namespace panorama {

struct ScaleVec3 {
    float x;
    float y;
    float z;
};

struct CScaleRectData {
    ScaleVec3 m_vOuterTL;   // +0x00
    ScaleVec3 m_vOuterBR;   // +0x0c
    float m_flCornerX;      // +0x18
    float m_flCornerY;      // +0x1c
    float m_flCornerZ;      // +0x20
    uint32_t m_Reserved24[3];
    ScaleVec3 m_vInnerTL;   // +0x30
    ScaleVec3 m_vInnerBR;   // +0x3c
    ScaleVec3 m_vClipTL;    // +0x48
    ScaleVec3 m_vClipBR;    // +0x54
    ScaleVec3 m_vUvTL;      // +0x60
    ScaleVec3 m_vUvBR;      // +0x6c
};
static_assert(offsetof(CScaleRectData, m_vInnerTL) == 0x30, "m_vInnerTL");
static_assert(offsetof(CScaleRectData, m_vClipTL) == 0x48, "m_vClipTL");
static_assert(offsetof(CScaleRectData, m_vUvTL) == 0x60, "m_vUvTL");

extern void ScaleEntryType1(void* pData, float flScaleX, float flScaleY);
extern void ScaleEntryType2(void* pData, float flScaleX, float flScaleY);

struct ScaleEntry {
    int32_t m_nType;
    uint32_t m_Reserved04;
    void* m_pData;
    uint64_t m_Reserved10;
};
static_assert(sizeof(ScaleEntry) == 0x18, "ScaleEntry");

struct CScaleEntryVector {
    int16_t m_nCount;
    uint16_t m_nCapacity;
    union {
        ScaleEntry* m_pElements;
        ScaleEntry m_InlineElement;
    };

    ScaleEntry* Base() {
        if (m_nCapacity == 0) {
            return nullptr;
        }
        return (m_nCapacity <= 1) ? &m_InlineElement : m_pElements;
    }

    void ScaleAll(float flScaleX, float flScaleY);
};

void CScaleEntryVector::ScaleAll(float flScaleX, float flScaleY) {
    ScaleEntry* pBegin = Base();
    ScaleEntry* pEnd = Base() + m_nCount;
    for (ScaleEntry* p = pBegin; p != pEnd; ++p) {
        if (p->m_nType == 1) {
            ScaleEntryType1(p->m_pData, flScaleX, flScaleY);
        } else if (p->m_nType == 2) {
            ScaleEntryType2(p->m_pData, flScaleX, flScaleY);
        } else if (p->m_nType == 3) {
            CScaleRectData* pRect = static_cast<CScaleRectData*>(p->m_pData);
            pRect->m_vOuterTL.x *= flScaleX;
            pRect->m_vOuterTL.y *= flScaleY;
            pRect->m_vOuterBR.x *= flScaleX;
            pRect->m_vOuterBR.y *= flScaleY;
            pRect->m_flCornerX *= flScaleX;
            pRect->m_flCornerY *= flScaleX;
            pRect->m_vInnerTL.x *= flScaleX;
            pRect->m_vInnerTL.y *= flScaleY;
            pRect->m_vInnerBR.x *= flScaleX;
            pRect->m_vInnerBR.y *= flScaleY;
            pRect->m_vUvTL.x *= flScaleX;
            pRect->m_vUvTL.y *= flScaleY;
            pRect->m_vUvBR.x *= flScaleX;
            pRect->m_vUvBR.y *= flScaleY;
            pRect->m_vClipTL.x *= flScaleX;
            pRect->m_vClipTL.y *= flScaleY;
            pRect->m_vClipBR.x *= flScaleX;
            pRect->m_vClipBR.y *= flScaleY;
        }
    }
}

} // namespace panorama
