// src: RTTI (`.?AVCDAC_NPC@@`, `.?AVCTakeDamageInfo@@`) - CDAC_NPC destructor cleaning up owned attack-record/combat state, maps, vector, CTakeDamageInfo, and chaining to CBaseEntity::~CBaseEntity (5 chunks, 778 B)
//   server.dll @ 0x2af4d0 (17B) + 0x2af4e1 (96B) + 0x2af541 (117B) + 0x2af5b6 (125B) + 0x2af633 (423B)
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlvector.h"

class CDAC_AttackRecordManager {
public:
    void RemoveRecord(void* pRecord);
};

extern CDAC_AttackRecordManager g_DACAttackRecordManager;

class IScriptVMForDamage {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void ReleaseInstance(void* hInstance); // +0x88
};

extern IScriptVMForDamage* g_pScriptVM;

struct LeanBuf12_t {
    int16_t m_nCount;
    int16_t m_nAllocated;
    union {
        uint8_t m_Fixed[12];
        void* m_pElements;
    };

    void* Base() {
        if (m_nAllocated == 0)
            return nullptr;
        return ((uint16_t)m_nAllocated <= 12) ? (void*)m_Fixed : m_pElements;
    }

    void ClearEntries();

    ~LeanBuf12_t() {
        m_nCount = 0;
        if ((uint16_t)m_nAllocated > 12) {
            g_pMemAlloc->Free(Base());
        }
        m_nAllocated = 12;
    }
};

struct DACAttackRecordHolder_t {
    uint64_t m_u00[2];
    LeanBuf12_t m_entries;          // +0x10..+0x28
    uint64_t m_u28[0x14];           // +0x28..+0xc8
    void* m_pRecord;                // +0xc8
    uint64_t m_uD0[3];              // +0xd0..+0xe8

    ~DACAttackRecordHolder_t() {
        m_entries.ClearEntries();
        if (m_pRecord) {
            g_DACAttackRecordManager.RemoveRecord(m_pRecord);
            m_pRecord = nullptr;
        }
    }
};

static_assert(sizeof(DACAttackRecordHolder_t) == 0xe8, "DACAttackRecordHolder_t size");
static_assert(offsetof(DACAttackRecordHolder_t, m_pRecord) == 0xc8, "m_pRecord offset");

struct NPCSub140_t {
    uint8_t m_state[0x140];
    ~NPCSub140_t();
};

class INPCSub448 {
public:
    virtual ~INPCSub448() = 0;
};

struct NPCSub5A8_t {
    uint8_t m_state[0x60];
    ~NPCSub5A8_t();
};

struct NPCSub610_t {
    uint8_t m_state[0x88];
    ~NPCSub610_t();
};

struct NonTrivialMap_t {
    uint8_t m_state[0x58];
    ~NonTrivialMap_t();
};

class CTakeDamageInfo {
public:
    virtual ~CTakeDamageInfo() {
        if (m_hScriptInstance) {
            g_pScriptVM->ReleaseInstance(m_hScriptInstance);
            m_hScriptInstance = nullptr;
        }
    }

    uint64_t m_fields[0x11];        // +0x08..+0x90
    void* m_hScriptInstance;        // +0x90
    uint64_t m_tail[2];             // +0x98..+0xa8
};

static_assert(offsetof(CTakeDamageInfo, m_hScriptInstance) == 0x90, "m_hScriptInstance offset");

class CBaseEntity {
public:
    virtual ~CBaseEntity();

    uint64_t m_base[0x87];          // +0x08..+0x440
};

class CDAC_NPC : public CBaseEntity {
public:
    virtual ~CDAC_NPC();

    NPCSub140_t* m_pSub440;                     // +0x440
    INPCSub448* m_pSub448;                      // +0x448
    uint64_t m_u450[0x13];                      // +0x450..+0x4e8
    CTakeDamageInfo m_takeDamageInfo;           // +0x4e8..+0x590 (0xa8 B)
    CUtlVector<uint64_t> m_vec590;              // +0x590..+0x5a8
    NPCSub5A8_t m_sub5A8;                       // +0x5a8..+0x608
    DACAttackRecordHolder_t* m_pRecordHolder;   // +0x608
    NPCSub610_t m_sub610;                       // +0x610..+0x698
    NonTrivialMap_t m_map698;                   // +0x698..+0x6f0
    NonTrivialMap_t m_map6F0;                   // +0x6f0..+0x748
    CUtlHashMapLarge<int, int> m_map748;        // +0x748..+0x7a0
    NonTrivialMap_t m_map7A0;                   // +0x7a0..+0x7f8
    NonTrivialMap_t m_map7F8;                   // +0x7f8..+0x850
};

CDAC_NPC::~CDAC_NPC() {
    if (m_pSub448) {
        delete m_pSub448;
        m_pSub448 = nullptr;
    }
    if (m_pSub440) {
        delete m_pSub440;
        m_pSub440 = nullptr;
    }
    if (m_pRecordHolder) {
        delete m_pRecordHolder;
        m_pRecordHolder = nullptr;
    }
}

static_assert(offsetof(CDAC_NPC, m_pSub440) == 0x440, "m_pSub440 offset");
static_assert(offsetof(CDAC_NPC, m_pSub448) == 0x448, "m_pSub448 offset");
static_assert(offsetof(CDAC_NPC, m_takeDamageInfo) == 0x4e8, "m_takeDamageInfo offset");
static_assert(offsetof(CDAC_NPC, m_vec590) == 0x590, "m_vec590 offset");
static_assert(offsetof(CDAC_NPC, m_sub5A8) == 0x5a8, "m_sub5A8 offset");
static_assert(offsetof(CDAC_NPC, m_pRecordHolder) == 0x608, "m_pRecordHolder offset");
static_assert(offsetof(CDAC_NPC, m_sub610) == 0x610, "m_sub610 offset");
static_assert(offsetof(CDAC_NPC, m_map748) == 0x748, "m_map748 offset");
static_assert(offsetof(CDAC_NPC, m_map7F8) == 0x7f8, "m_map7F8 offset");
