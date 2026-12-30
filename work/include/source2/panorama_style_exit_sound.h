#pragma once
#include "panorama_style_border.h"
#include "tier1/utlvector.h"

namespace panorama {

// src: client.dll:0xb49ea0, 0xb4d320 (CUtlString element inside style property string lists)
class CStyleUtlString {
public:
    CStyleUtlString() : m_pString(nullptr) {}
    CStyleUtlString(const CStyleUtlString& rhs) : m_pString(nullptr) {
        Set(rhs.Get());
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* psz); // src: client.dll:0xbf7c40

    char* m_pString;
};
static_assert(sizeof(CStyleUtlString) == 0x08, "CStyleUtlString size");

// src: client.dll:0xb4d320 (CUtlVector<CUtlString>::AddVectorToTail, 177 B, 6ch)
class CStyleStringVector {
public:
    const CStyleUtlString* Base() const { return m_pMemory; }
    int Count() const { return m_Size; }
    void GrowVector(int nDelta);                             // src: client.dll:0x0c0370
    int AddVectorToTail(const CStyleStringVector& src);      // src: client.dll:0xb4d320 (177 B, 6ch)

    void CopyFrom(const CStyleStringVector& src) {
        int nSrcCount = src.m_Size;
        if (nSrcCount != 0) {
            GrowVector(nSrcCount);
            for (int i = 0; i < nSrcCount; ++i) {
                CopyConstruct(&m_pMemory[i], src.m_pMemory[i]);
            }
        }
    }

    int m_Size;               // +0x00
    CStyleUtlString* m_pMemory; // +0x08
    int m_nAllocationCount;   // +0x10
    int m_nGrowSize;          // +0x14
};
static_assert(sizeof(CStyleStringVector) == 0x18, "CStyleStringVector size");

// src: RTTI (.?AVCStylePropertyExitSound@panorama@@, client.dll:0xb49ea0, 172 B, 9ch)
class CStylePropertyExitSound : public CStyleProperty {
public:
    void GetValueAsString(CFmtStrN<1024, false>* pOut) const; // src: client.dll:0xb4a0d0
    void Merge(CStylePropertyExitSound* pTarget) const; // src: client.dll:0xb49ea0 (172 B, 9ch)

    CStyleStringVector m_vecSounds; // +0x10..+0x28
};
static_assert(offsetof(CStylePropertyExitSound, m_vecSounds) == 0x10, "CStylePropertyExitSound::m_vecSounds");
static_assert(sizeof(CStylePropertyExitSound) == 0x28, "CStylePropertyExitSound size");

} // namespace panorama
