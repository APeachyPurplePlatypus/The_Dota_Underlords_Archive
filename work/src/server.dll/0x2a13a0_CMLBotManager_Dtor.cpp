// src: RTTI (`.?AVCMLBotManager@@`) - CMLBotManager destructor closing m_pLogFile via g_pFullFileSystem and destroying maps/vectors (1 chunk, 751 B)
//   server.dll @ 0x2a13a0 (751B)
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlvector.h"

class IBaseFileSystem {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Close(void* pFile) = 0; // +0x18
};

class IAppSystemPlaceholder {
public:
    virtual void AppSysSlot0() = 0;
};

class IFullFileSystem : public IAppSystemPlaceholder, public IBaseFileSystem {
};

extern IFullFileSystem* g_pFullFileSystem;

struct NonTrivialMap_t {
    uint8_t m_state[0x58];
    ~NonTrivialMap_t();
};

class CMLBotManager {
public:
    virtual ~CMLBotManager();

    uint64_t m_u08;                                 // +0x08
    CUtlVector<uint64_t> m_vec10;                   // +0x10
    CUtlVector<uint64_t> m_vec28;                   // +0x28
    CUtlVector<uint64_t> m_vec40;                   // +0x40
    NonTrivialMap_t m_map58;                        // +0x58
    CUtlVector<uint64_t> m_vecB0;                   // +0xb0
    void* m_pLogFile;                               // +0xc8
    uint64_t m_uD0[5];                              // +0xd0..+0xf8
    NonTrivialMap_t m_mapF8;                        // +0xf8
    CUtlHashMapLarge<int, int> m_map150;            // +0x150
};

CMLBotManager::~CMLBotManager() {
    if (m_pLogFile) {
        g_pFullFileSystem->Close(m_pLogFile);
    }
}

static_assert(sizeof(CMLBotManager) == 0x1a8, "CMLBotManager size");
static_assert(offsetof(CMLBotManager, m_pLogFile) == 0xc8, "m_pLogFile offset");
static_assert(offsetof(CMLBotManager, m_map150) == 0x150, "m_map150 offset");
