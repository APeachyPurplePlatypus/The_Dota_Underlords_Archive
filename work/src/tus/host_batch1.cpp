// src: host.dll DAC data definition scalar deleting destructors (batch 1, game domain).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

extern void* operator new(size_t size);
extern void operator delete(void* ptr, size_t size);

template <typename T>
struct CUtlMemHost1 {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    uint32_t m_nGrowSize;       // +0x0c

    void Purge() {
        if ((m_nGrowSize & 0xc0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CUtlMemHost1() {
        Purge();
    }
};

template <typename T>
struct CUtlVecHost1 {
    int32_t m_Size;         // +0x00
    int32_t m_Align04;      // +0x04
    CUtlMemHost1<T> m_Mem;  // +0x08

    void RemoveAll() {
        m_Size = 0;
        m_Mem.Purge();
    }

    ~CUtlVecHost1() {
        RemoveAll();
    }
};

struct CBufferStringOrUtlString_Host1 {
    char* m_pString;

    void Purge(); // src: host.dll:0x2a20e0

    ~CBufferStringOrUtlString_Host1() {
        if (m_pString) {
            Purge();
        }
    }
};

// src: RTTI - base class for DAC definition structs (vftable host.dll:0x33d250, sizeof=0x08)
class IDACGameDefinition {
public:
    virtual ~IDACGameDefinition() {}
    virtual void PureFunc1() = 0;
    virtual void VirtualFunc2();
    virtual void VirtualFunc3();
    virtual void VirtualFunc4();
    virtual void VirtualFunc5();
};
static_assert(sizeof(IDACGameDefinition) == 0x08, "IDACGameDefinition size");

// src: RTTI - host.dll:0x1de680 (244 B) DAC_BotDifficulty_t::~DAC_BotDifficulty_t (scalar deleting dtor, sizeof=0x50)
class DAC_BotDifficulty_t : public IDACGameDefinition {
public:
    uint64_t m_Field08;
    uint64_t m_Field10;
    CUtlVecHost1<uint64_t> m_Vec18; // +0x18..+0x30
    CUtlVecHost1<uint64_t> m_Vec30; // +0x30..+0x48
    uint64_t m_Field48;

    void PureFunc1() override;
    DAC_BotDifficulty_t();
};
static_assert(sizeof(DAC_BotDifficulty_t) == 0x50, "DAC_BotDifficulty_t size");

struct CEmptyVec_Host1 {
    int32_t m_Size;
    uint32_t m_Align04;
    uint64_t m_Ptr;
    uint64_t m_Alloc;

    ~CEmptyVec_Host1() {
        m_Size = 0;
    }
};

// src: RTTI - host.dll:0x1dfde0 (208 B) DAC_WaveData_t::~DAC_WaveData_t (scalar deleting dtor, sizeof=0x80)
class DAC_WaveData_t : public IDACGameDefinition {
public:
    uint64_t m_Field08;
    uint64_t m_Field10;
    CBufferStringOrUtlString_Host1 m_Str18; // +0x18
    CBufferStringOrUtlString_Host1 m_Str20; // +0x20
    CBufferStringOrUtlString_Host1 m_Str28; // +0x28
    uint64_t m_Field30;
    CUtlVecHost1<uint64_t> m_Vec38;         // +0x38..+0x50
    CEmptyVec_Host1 m_Vec50;                // +0x50..+0x68
    CEmptyVec_Host1 m_Vec68;                // +0x68..+0x80

    void PureFunc1() override;
    DAC_WaveData_t();
};
static_assert(sizeof(DAC_WaveData_t) == 0x80, "DAC_WaveData_t size");

// src: RTTI - host.dll:0x1dfeb0 (259 B) DACStreetfightDef::~DACStreetfightDef (scalar deleting dtor, sizeof=0x78)
class DACStreetfightDef : public IDACGameDefinition {
public:
    uint64_t m_Field08;
    CBufferStringOrUtlString_Host1 m_Str10; // +0x10
    uint64_t m_Field18;
    uint64_t m_Field20;
    uint64_t m_Field28;
    uint64_t m_Field30;
    uint64_t m_Field38;
    uint64_t m_Field40;
    CUtlVecHost1<uint64_t> m_Vec48;         // +0x48..+0x60
    CUtlVecHost1<uint64_t> m_Vec60;         // +0x60..+0x78

    void PureFunc1() override;
    DACStreetfightDef();
};
static_assert(sizeof(DACStreetfightDef) == 0x78, "DACStreetfightDef size");

DAC_BotDifficulty_t::DAC_BotDifficulty_t() {}
DAC_WaveData_t::DAC_WaveData_t() {}
DACStreetfightDef::DACStreetfightDef() {}
