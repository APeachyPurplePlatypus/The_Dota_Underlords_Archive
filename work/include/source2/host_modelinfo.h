#pragma once
// src: host.dll:0x1e5a60..0x1e5c4d (CGameModelInfoServer)
// Reconstructed Source 2 header: host_modelinfo.h (standalone host.dll header).

#include <atomic>
#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy
}

struct VectorModelInfo {
    float x, y, z;

    bool operator==(const VectorModelInfo& other) const; // src: host.dll:0x1e5a00
    void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f) {
        x = ix;
        y = iy;
        z = iz;
    }
};
static_assert(sizeof(VectorModelInfo) == 12, "VectorModelInfo size");

extern VectorModelInfo g_vec3ModelOrigin; // src: host.dll:0x3a8b20 (.data/.bss vec3_origin; distinct identifier avoids C2371 with tier1/kv3.h Vector vec3_origin)

class CModelRuntime {
public:
    void GetBounds(VectorModelInfo& mins, VectorModelInfo& maxs) const;       // src: host.dll:0x29b300
    void GetRenderBounds(VectorModelInfo& mins, VectorModelInfo& maxs) const; // src: host.dll:0x29b3b0
};

struct ModelResourceBinding_t {
    CModelRuntime* m_pModel;       // +0x00
    const char** m_ppResourceName; // +0x08
    uint64_t m_nResourceID;        // +0x10
    std::atomic<int> m_nRefCount;  // +0x18
};
static_assert(offsetof(ModelResourceBinding_t, m_nRefCount) == 0x18, "ModelResourceBinding_t::m_nRefCount offset");

struct HModelStrongHandle {
    const ModelResourceBinding_t* m_pBinding;
    HModelStrongHandle() : m_pBinding(nullptr) {}
    explicit HModelStrongHandle(const ModelResourceBinding_t* pBinding) : m_pBinding(pBinding) {}
    HModelStrongHandle(const HModelStrongHandle& other) : m_pBinding(other.m_pBinding) {}
};

class CGameModelInfoServer {
public:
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
    virtual void Slot11() = 0;
    virtual HModelStrongHandle FindOrLoadModel(const char* pszName); // +0x60 (slot 12), src: host.dll:0x1e5a60 (167B, 3 chunks)
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void GetModelRenderBounds(HModelStrongHandle hModel, VectorModelInfo& mins, VectorModelInfo& maxs); // +0x78 (slot 15), src: host.dll:0x1e5c50 (157B)
    virtual void GetModelBounds(HModelStrongHandle hModel, VectorModelInfo& mins, VectorModelInfo& maxs) = 0;   // +0x80 (slot 16)

    bool IsModelLoaded(const char* pszName);                                          // src: host.dll:0x1e5b40 (60B)
    bool GetModelName(const HModelStrongHandle* pModel, char* pOutBuf, int nBufSize); // src: host.dll:0x1e5b80 (80B)
    float GetModelRadius(const HModelStrongHandle* pModel);                           // src: host.dll:0x1e5be0 (109B)
};
