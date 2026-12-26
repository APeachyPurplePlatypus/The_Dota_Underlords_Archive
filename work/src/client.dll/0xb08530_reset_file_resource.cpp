// src: guess - reset/invalidate file-backed panorama resource (client.dll:0xb08530, 141 B)
// src: str "(memory)" @ client.dll:0xcc0470; imp:tier0.dll!V_stricmp_fast
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)
#include <stdint.h>
#include <string.h>

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pStr1, const char* pStr2); // src: imp:tier0.dll!V_stricmp_fast

inline int V_strlen(const char* str) {
    return (int)strlen(str);
}

namespace panorama {

struct IManagedResource {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Release() = 0; // +0x58
};

struct CFileBackedResource {
    uint64_t m_Reserved00[0x12];
    bool m_bNeedsReload;          // +0x90
    uint8_t m_Reserved91[7];
    const char* m_pszFileName;    // +0x98
    uint64_t m_ReservedA0[4];
    IManagedResource* m_pCache;   // +0xc0
    IManagedResource* m_pMain;    // +0xc8

    bool ResetForReload();
};

bool CFileBackedResource::ResetForReload() {
    if (m_pMain != nullptr && m_pszFileName != nullptr && V_strlen(m_pszFileName) > 0 && V_stricmp_fast(m_pszFileName, "(memory)") != 0) {
        m_bNeedsReload = true;
        if (m_pMain != nullptr) {
            m_pMain->Release();
            m_pMain = nullptr;
        }
    }
    if (m_pCache != nullptr) {
        m_pCache->Release();
        m_pCache = nullptr;
    }
    return true;
}

} // namespace panorama
