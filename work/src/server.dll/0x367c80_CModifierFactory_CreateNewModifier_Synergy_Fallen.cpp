// src: RTTI (.?AV?$CModifierFactory@VCDAC_Modifier_Synergy_Fallen@@@@)
// Reconstructed CModifierFactory<CDAC_Modifier_Synergy_Fallen>::CreateNewModifier (server.dll:0x367c80, 63 B).
// Out-of-line constructor at server.dll:0x3772a0 (329 B), sizeof == 0x910.

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

inline void* operator new(size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}

inline void operator delete(void* pMem) noexcept {}

class CDAC_Modifier;

class IModifierFactory {
public:
    virtual ~IModifierFactory() {}
    virtual CDAC_Modifier* CreateNewModifier() = 0;
    virtual bool IsModifier(CDAC_Modifier* pModifier) = 0;
};

struct CModifierParticleStorage {
    uint8_t m_InlineParticles[0x778];
};

class CDOTA_Buff {
public:
    virtual ~CDOTA_Buff() {}
    void* m_pOwner;                  // +0x08
    IModifierFactory* m_pFactory;    // +0x10
    uint8_t m_BuffFields[0xb0];      // +0x18..+0xc8
};

class CDAC_Modifier : public CDOTA_Buff {
public:
    virtual ~CDAC_Modifier() {}
    CModifierParticleStorage m_ParticleStorage; // +0xc8..+0x840
};
static_assert(sizeof(CDAC_Modifier) == 0x840, "CDAC_Modifier size");

struct CUtlVectorMember {
    int32_t m_Size;
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
};

class CDAC_Modifier_Synergy_Fallen : public CDAC_Modifier {
public:
    CDAC_Modifier_Synergy_Fallen(); // server.dll:0x3772a0 (329 B)

    uint64_t m_nSynergyState0;      // +0x840
    uint64_t m_nSynergyState1;      // +0x848
    CUtlVectorMember m_vec0;        // +0x850
    CUtlVectorMember m_vec1;        // +0x868
    CUtlVectorMember m_vec2;        // +0x880
    CUtlVectorMember m_vec3;        // +0x898
    CUtlVectorMember m_vec4;        // +0x8b0
    CUtlVectorMember m_vec5;        // +0x8c8
    CUtlVectorMember m_vec6;        // +0x8e0
    CUtlVectorMember m_vec7;        // +0x8f8
};
static_assert(sizeof(CDAC_Modifier_Synergy_Fallen) == 0x910, "CDAC_Modifier_Synergy_Fallen size");

template <typename T>
class CModifierFactory : public IModifierFactory {
public:
    CDAC_Modifier* CreateNewModifier() override {
        T* pModifier = new T;
        pModifier->m_pFactory = this;
        return pModifier;
    }

    bool IsModifier(CDAC_Modifier* pModifier) override {
        return pModifier->m_pFactory == this;
    }
};

template class CModifierFactory<CDAC_Modifier_Synergy_Fallen>;
