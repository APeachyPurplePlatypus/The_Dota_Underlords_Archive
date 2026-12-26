// src: guess - operator= of struct with CNetworkVar-guarded fields, 0x104-byte bulk array, and StrongResourceHandle_t
// Target: client.dll:0x304730 (1,074 B, /GL LTCG, 14.29.30148)

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

struct ResourceBinding_t {
    void* m_pData;          // +0x00
    uint64_t m_nName;       // +0x08
    uint32_t m_nFlags;      // +0x10
    uint32_t m_nReserved14; // +0x14
    // volatile: atomic refcount updated by lock inc/dec dword ptr [rxx+0x18]
    volatile long m_nRefs;  // +0x18
};

struct IResourceHandleUtils {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void DestroyResource(const ResourceBinding_t* pBinding) = 0; // +0x10
    virtual void OnAcquireHandle(const ResourceBinding_t* pBinding, int nMode, const ResourceBinding_t** ppBinding) = 0; // +0x18
    virtual void OnReleaseHandle(const ResourceBinding_t* pBinding, int nMode, const ResourceBinding_t** ppBinding) = 0; // +0x20
};

extern IResourceHandleUtils* g_pResourceHandleUtils; // src: client.dll:0x111bc68

struct StrongResourceHandle_t {
    const ResourceBinding_t* m_pBinding; // +0x00

    void Release() {
        const ResourceBinding_t* pBinding = m_pBinding;
        if (pBinding && g_pResourceHandleUtils) {
            if (pBinding->m_nFlags & 0x20u) {
                g_pResourceHandleUtils->OnReleaseHandle(pBinding, 2, &m_pBinding);
                pBinding = m_pBinding;
            }
            _InterlockedDecrement(&const_cast<ResourceBinding_t*>(pBinding)->m_nRefs);
            if (g_pResourceHandleUtils && m_pBinding->m_nRefs == 0) {
                g_pResourceHandleUtils->DestroyResource(m_pBinding);
            }
            m_pBinding = nullptr;
        }
    }

    void SetNoAlias(const StrongResourceHandle_t& other) {
        Release();
        const ResourceBinding_t* pNew = other.m_pBinding;
        m_pBinding = pNew;
        if (pNew) {
            if (pNew->m_nFlags & 0x20u) {
                g_pResourceHandleUtils->OnAcquireHandle(pNew, 2, &m_pBinding);
                pNew = m_pBinding;
            }
            _InterlockedIncrement(&const_cast<ResourceBinding_t*>(pNew)->m_nRefs);
        }
    }
};

template <typename T>
static inline void AssignIfChanged(T& dst, T val) {
    if (dst != val) {
        dst = val;
    }
}

// src: guess - network-synced settings record with StrongResourceHandle_t at +0x190
struct StrongHandleNetRecord {
    uint64_t m_q00;                // +0x00
    uint8_t m_b08;                 // +0x08
    uint8_t m_a09[3];
    uint32_t m_d0C;                // +0x0c
    uint8_t m_b10;                 // +0x10
    uint8_t m_b11;                 // +0x11
    uint16_t m_w12;
    float m_fl14;                  // +0x14
    uint8_t m_b18;                 // +0x18
    uint8_t m_b19;                 // +0x19
    uint8_t m_b1A;                 // +0x1a
    uint8_t m_b1B;                 // +0x1b
    uint8_t m_b1C;                 // +0x1c
    uint8_t m_a1D[3];
    float m_fl20;                  // +0x20
    uint32_t m_d24;                // +0x24
    float m_fl28;                  // +0x28
    float m_fl2C;                  // +0x2c
    float m_fl30;                  // +0x30
    uint8_t m_b34;                 // +0x34
    uint8_t m_a35[3];
    float m_fl38;                  // +0x38
    float m_fl3C;                  // +0x3c
    float m_fl40;                  // +0x40
    uint32_t m_d44;                // +0x44
    float m_fl48;                  // +0x48
    float m_fl4C;                  // +0x4c
    float m_fl50;                  // +0x50
    uint32_t m_aBulk54[65];        // +0x54..+0x157 (0x104 bytes)
    uint32_t m_d158;               // +0x158
    uint32_t m_d15C;               // +0x15c
    float m_fl160;                 // +0x160
    float m_fl164;                 // +0x164
    float m_fl168;                 // +0x168
    float m_fl16C;                 // +0x16c
    uint8_t m_b170;                // +0x170
    uint8_t m_a171[3];
    uint32_t m_d174;               // +0x174
    uint32_t m_d178;               // +0x178
    uint32_t m_d17C;               // +0x17c
    uint32_t m_d180;               // +0x180
    uint32_t m_d184;               // +0x184
    uint32_t m_d188;               // +0x188
    uint32_t m_d18C;               // +0x18c
    StrongResourceHandle_t m_hRes; // +0x190
    uint32_t m_d198;               // +0x198
    uint32_t m_d19C;               // +0x19c
    uint32_t m_d1A0;               // +0x1a0
    uint32_t m_d1A4;               // +0x1a4
    uint32_t m_d1A8;               // +0x1a8
    uint32_t m_d1AC;               // +0x1ac
    uint32_t m_d1B0;               // +0x1b0
    uint32_t m_d1B4;               // +0x1b4
    uint8_t m_b1B8;                // +0x1b8
    uint8_t m_b1B9;                // +0x1b9
    uint8_t m_b1BA;                // +0x1ba
    uint8_t m_b1BB;                // +0x1bb
    uint32_t m_d1BC;               // +0x1bc
    uint32_t m_d1C0;               // +0x1c0
    uint32_t m_d1C4;               // +0x1c4
    uint32_t m_d1C8;               // +0x1c8
    uint32_t m_d1CC;               // +0x1cc
    uint32_t m_d1D0;               // +0x1d0
    uint32_t m_d1D4;               // +0x1d4
    uint64_t m_q1D8;               // +0x1d8
    uint32_t m_d1E0;               // +0x1e0

    StrongHandleNetRecord& operator=(const StrongHandleNetRecord& other);
};
static_assert(offsetof(StrongHandleNetRecord, m_aBulk54) == 0x54, "m_aBulk54");
static_assert(offsetof(StrongHandleNetRecord, m_d158) == 0x158, "m_d158");
static_assert(offsetof(StrongHandleNetRecord, m_hRes) == 0x190, "m_hRes");
static_assert(offsetof(StrongHandleNetRecord, m_d1E0) == 0x1e0, "m_d1E0");

StrongHandleNetRecord& StrongHandleNetRecord::operator=(const StrongHandleNetRecord& other) {
    m_b08 = other.m_b08;
    AssignIfChanged(m_d0C, other.m_d0C);
    AssignIfChanged(m_b10, other.m_b10);
    AssignIfChanged(m_b11, other.m_b11);
    AssignIfChanged(m_fl14, other.m_fl14);
    AssignIfChanged(m_b18, other.m_b18);
    AssignIfChanged(m_b19, other.m_b19);
    AssignIfChanged(m_b1A, other.m_b1A);
    AssignIfChanged(m_b1B, other.m_b1B);
    AssignIfChanged(m_b1C, other.m_b1C);
    AssignIfChanged(m_fl20, other.m_fl20);
    AssignIfChanged(m_d24, other.m_d24);
    AssignIfChanged(m_fl28, other.m_fl28);
    AssignIfChanged(m_fl2C, other.m_fl2C);
    AssignIfChanged(m_fl30, other.m_fl30);
    AssignIfChanged(m_b34, other.m_b34);
    AssignIfChanged(m_fl38, other.m_fl38);
    AssignIfChanged(m_fl3C, other.m_fl3C);
    AssignIfChanged(m_fl40, other.m_fl40);
    AssignIfChanged(m_d44, other.m_d44);
    AssignIfChanged(m_fl48, other.m_fl48);
    AssignIfChanged(m_fl4C, other.m_fl4C);
    AssignIfChanged(m_fl50, other.m_fl50);
    memcpy(m_aBulk54, other.m_aBulk54, sizeof(m_aBulk54));
    AssignIfChanged(m_d158, other.m_d158);
    AssignIfChanged(m_d15C, other.m_d15C);
    AssignIfChanged(m_fl160, other.m_fl160);
    AssignIfChanged(m_fl164, other.m_fl164);
    AssignIfChanged(m_fl168, other.m_fl168);
    AssignIfChanged(m_fl16C, other.m_fl16C);
    AssignIfChanged(m_b170, other.m_b170);
    m_d174 = other.m_d174;
    m_d178 = other.m_d178;
    m_d17C = other.m_d17C;
    m_d180 = other.m_d180;
    m_d184 = other.m_d184;
    m_d188 = other.m_d188;
    m_hRes.SetNoAlias(other.m_hRes);
    m_d198 = other.m_d198;
    m_d19C = other.m_d19C;
    m_d1A0 = other.m_d1A0;
    m_d1A4 = other.m_d1A4;
    m_d1A8 = other.m_d1A8;
    m_d1AC = other.m_d1AC;
    m_d1B0 = other.m_d1B0;
    m_d1B4 = other.m_d1B4;
    m_b1B8 = other.m_b1B8;
    m_b1B9 = other.m_b1B9;
    m_b1BA = other.m_b1BA;
    m_d1BC = other.m_d1BC;
    m_d1C0 = other.m_d1C0;
    m_d1C4 = other.m_d1C4;
    m_d1C8 = other.m_d1C8;
    m_d1CC = other.m_d1CC;
    m_d1D0 = other.m_d1D0;
    m_q1D8 = other.m_q1D8;
    m_d1E0 = other.m_d1E0;
    return *this;
}
