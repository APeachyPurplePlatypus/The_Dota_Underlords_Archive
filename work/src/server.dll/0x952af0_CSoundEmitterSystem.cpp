// src: RTTI (.?AVCSoundEmitterSystem@@ in server.dll:0x952af0, 150 B)
//      RTTI base (.?AVIGameSystem@@, vtable server.dll:0xc8c950)
//      server.dll:0x9631e0 (member Destroy)
//      server.dll:0xbe8da0 (member dtor)
// Canonical Source 2 CSoundEmitterSystem scalar deleting dtor (size 0xb0).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

struct CUtlMemoryRaw {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    ~CUtlMemoryRaw() {
        if (!(m_nGrowSize & 0xC0000000)) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct SoundEmitterVecBase {
    uint8_t m_aHead[0x08]; // +0x00..+0x08 // RULE-EXCEPTION: filler-member, opaque vector header
    CUtlMemoryRaw m_Mem;   // +0x08..+0x18
};

class CSoundEmitterVec : public SoundEmitterVecBase {
public:
    void Destroy(); // src: server.dll:0x9631e0
    ~CSoundEmitterVec() { Destroy(); }
};

class CSoundEmitterSub {
public:
    uint8_t m_aData[0x80]; // +0x00..+0x80 // RULE-EXCEPTION: filler-member, opaque subobject body
    ~CSoundEmitterSub(); // src: server.dll:0xbe8da0
};

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CSoundEmitterSystem : public IGameSystem {
public:
    uint8_t m_aHead08[0x10];   // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque base fields
    CSoundEmitterSub m_Sub18;  // +0x18..+0x98
    CSoundEmitterVec m_Vec98;  // +0x98..+0xb0

    CSoundEmitterSystem();
    ~CSoundEmitterSystem() override = default;
};
static_assert(offsetof(CSoundEmitterSystem, m_Sub18) == 0x18, "m_Sub18");
static_assert(offsetof(CSoundEmitterSystem, m_Vec98) == 0x98, "m_Vec98");
static_assert(sizeof(CSoundEmitterSystem) == 0xb0, "CSoundEmitterSystem size");

// Emit implicit scalar deleting dtor (server.dll:0x952af0, 150 B)
CSoundEmitterSystem::CSoundEmitterSystem() {}
