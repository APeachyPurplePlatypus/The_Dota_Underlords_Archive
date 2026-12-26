// src: RTTI (Source 2 CNetworkVar reset, server.dll:0x865140)
#define GAME_DLL
#include "source2/networkvar.h"

struct Color32 {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    Color32() : r(0), g(0), b(0), a(0) {}
    Color32(uint8_t r_, uint8_t g_, uint8_t b_, uint8_t a_) : r(r_), g(g_), b(b_), a(a_) {}

    bool operator!=(const Color32& other) const {
        return *reinterpret_cast<const uint32_t*>(this) != *reinterpret_cast<const uint32_t*>(&other);
    }
};

class CNetworkedStateReset {
public:
    typedef CNetworkedStateReset ThisClass;

    virtual ~CNetworkedStateReset();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t pathIndex);

    uint8_t m_aPrefixFields[0x0c]; // +0x08..+0x14
    int32_t m_hTarget;             // +0x14
    void* m_pOwner;                // +0x18
    uint8_t m_aMidFields[0x10];    // +0x20..+0x30
    CNetworkVar(int32_t, m_nParamA); // +0x30
    CNetworkVar(int32_t, m_nParamB); // +0x34
    CNetworkVar(int32_t, m_nParamC); // +0x38
    CNetworkVar(Color32, m_clrTint); // +0x3c
    CNetworkVar(bool, m_bActive);    // +0x40
    bool m_bPending;                 // +0x41

    void ResetForOwner(void* pOwner);
};

static_assert(offsetof(CNetworkedStateReset, m_pOwner) == 0x18, "m_pOwner");
static_assert(offsetof(CNetworkedStateReset, m_nParamA) == 0x30, "m_nParamA");
static_assert(offsetof(CNetworkedStateReset, m_clrTint) == 0x3c, "m_clrTint");
static_assert(offsetof(CNetworkedStateReset, m_bActive) == 0x40, "m_bActive");
static_assert(offsetof(CNetworkedStateReset, m_bPending) == 0x41, "m_bPending");

void CNetworkedStateReset::ResetForOwner(void* pOwner) {
    m_pOwner = pOwner;
    m_nParamA = 0;
    m_nParamB = 0;
    m_nParamC = 0;
    Color32 defaultColor(0, 0, 0, 255);
    m_hTarget = -1;
    m_clrTint = defaultColor;
    m_bPending = false;
    m_bActive = false;
}
