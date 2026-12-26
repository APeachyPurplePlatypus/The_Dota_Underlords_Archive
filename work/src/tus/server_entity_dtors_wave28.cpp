// src: server.dll Entity & GameSystem Wave 28 (5 canonical 14.29.30148 funcs = 2,369 B):
//      0x3b5e90 CBaseLightProbeVolume::~CBaseLightProbeVolume (593 B, /GL LTCG)
//      0x6e4fe0 CLinkedEntity6E4FE0::`scalar deleting destructor' (254 B)
//      0x1aa920 CBytePatternBuilder::BuildDefaultSequence (374 B)
//      0x31c5d0 CEngineStringQuery::QueryString (397 B)
//      0x2a13a0 CMLBotManager::~CMLBotManager (751 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/resource_strong_handle.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utllinkedlist.h"
#include "source2/tier1/utlvector.h"

void operator delete(void* ptr, size_t size) noexcept; // src: server.dll:0xb7f090

// ============================================================================
// 1. server.dll:0x3b5e90 (593 B, /GL) — CBaseLightProbeVolume::~CBaseLightProbeVolume()
// ============================================================================
struct ProbeHashEntry_t {
    uint32_t m_nFlagsAndHash;
    uint32_t m_aEntryData[19];
};
static_assert(sizeof(ProbeHashEntry_t) == 0x50, "ProbeHashEntry_t size");

class CProbeHashtable {
public:
    ~CProbeHashtable() {
        if (m_nUsed != 0) {
            int nRemain = m_nUsed;
            ProbeHashEntry_t* pEntries = m_Memory.Base();
            for (int i = m_Memory.NumAllocated() - 1; i >= 0; --i) {
                ProbeHashEntry_t& e = pEntries[i];
                if (static_cast<int32_t>(e.m_nFlagsAndHash) >= 0) {
                    e.m_nFlagsAndHash = 0x80000000u;
                    if (--nRemain == 0) {
                        break;
                    }
                }
            }
            m_nUsed = 0;
        }
    }

    CUtlMemory<ProbeHashEntry_t> m_Memory; // +0x00..+0x0f
    int32_t m_nUsed;                       // +0x10
};

class CProbeSubRegion {
public:
    ~CProbeSubRegion(); // src: server.dll:0xbf5d80
    uint64_t m_aRegionState[(0xfa0 - 0x70) / 8];
};
static_assert(sizeof(CProbeSubRegion) == 0xfa0 - 0x70, "CProbeSubRegion size");

class IToolObject {
public:
    virtual ~IToolObject() {}
};

class CBaseLightProbeVolume : public IToolObject {
public:
    virtual ~CBaseLightProbeVolume();

    uint64_t m_ullToolState;                                          // +0x08
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeTex;  // +0x10
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hAmbientTex;     // +0x18
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hIrradianceTex;  // +0x20
    uint64_t m_aProbeParams[(0x70 - 0x28) / 8];                       // +0x28..+0x6f
    CProbeSubRegion m_SubRegion;                                      // +0x70..+0xf9f
    CProbeHashtable m_ProbeMap;                                       // +0xfa0

    static int32_t s_nInstanceCount;
    static CStrongHandle<InfoForResourceTypeCTextureBase> s_hDefaultTexture;
};
static_assert(offsetof(CBaseLightProbeVolume, m_hLightProbeTex) == 0x10, "m_hLightProbeTex");
static_assert(offsetof(CBaseLightProbeVolume, m_hAmbientTex) == 0x18, "m_hAmbientTex");
static_assert(offsetof(CBaseLightProbeVolume, m_hIrradianceTex) == 0x20, "m_hIrradianceTex");
static_assert(offsetof(CBaseLightProbeVolume, m_SubRegion) == 0x70, "m_SubRegion");
static_assert(offsetof(CBaseLightProbeVolume, m_ProbeMap) == 0xfa0, "m_ProbeMap");

int32_t CBaseLightProbeVolume::s_nInstanceCount = 0;
CStrongHandle<InfoForResourceTypeCTextureBase> CBaseLightProbeVolume::s_hDefaultTexture;

CBaseLightProbeVolume::~CBaseLightProbeVolume()
{
    if (--s_nInstanceCount == 0) {
        s_hDefaultTexture.~CStrongHandle();
    }
}

// ============================================================================
// 2. server.dll:0x6e4fe0 (254 B) — CLinkedEntity6E4FE0::`scalar deleting destructor'
// ============================================================================
class CBaseEntity {
public:
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0
    uint64_t m_aEntityState[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

class CLinkedEntity6E4FE0 : public CBaseEntity {
public:
    CUtlLinkedList<uint32_t, uint16_t> m_listItems; // +0x440..+0x467
    uint64_t m_ullListMeta0;                        // +0x468
    uint64_t m_ullListMeta1;                        // +0x470
};
static_assert(sizeof(CLinkedEntity6E4FE0) == 0x478, "CLinkedEntity6E4FE0 size");
static_assert(offsetof(CLinkedEntity6E4FE0, m_listItems) == 0x440, "m_listItems");

// ============================================================================
// 4. server.dll:0x1aa920 (374 B) — CBytePatternBuilder::BuildDefaultSequence
// ============================================================================
class CBytePatternBuilder {
public:
    uint64_t m_aPrefixState[0x2b8 / 8]; // +0x00..+0x2b7
    CUtlVector<uint8_t> m_vecBytes;     // +0x2b8

    void BuildDefaultSequence();
};
static_assert(offsetof(CBytePatternBuilder, m_vecBytes) == 0x2b8, "m_vecBytes");

void CBytePatternBuilder::BuildDefaultSequence()
{
    m_vecBytes.EnsureCapacity(16);
    for (uint32_t i = 0; i < 16; ++i) {
        m_vecBytes.AddToTail(static_cast<uint8_t>(i - 0x38));
    }
}

// ============================================================================
// 5. server.dll:0x31c5d0 (397 B) — CEngineStringQuery::QueryString
// ============================================================================
class IStringReader {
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
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual int ReadString(int nId, char* pBuf, int nBufSize) = 0; // +0x88
};

class IEngineStringHost {
public:
    virtual void Slot(int);
    virtual void S1();  virtual void S2();  virtual void S3();  virtual void S4();
    virtual void S5();  virtual void S6();  virtual void S7();  virtual void S8();
    virtual void S9();  virtual void S10(); virtual void S11(); virtual void S12();
    virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16();
    virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20();
    virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24();
    virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28();
    virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32();
    virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36();
    virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40();
    virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44();
    virtual void S45(); virtual void S46(); virtual void S47(); virtual void S48();
    virtual void S49(); virtual void S50(); virtual void S51(); virtual void S52();
    virtual void S53(); virtual void S54(); virtual void S55(); virtual void S56();
    virtual void S57(); virtual void S58(); virtual void S59(); virtual void S60();
    virtual void S61();
    virtual IStringReader* GetStringReader() = 0; // slot 62 = +0x1f0
};
extern IEngineStringHost* g_pEngineStringHost;

class CUtlCharVec {
public:
    void GrowAndZero(int nDelta); // src: server.dll:0x379350

    int32_t m_Size;
    CUtlMemory<char> m_Memory;
};

bool QueryEngineString(CUtlCharVec* pVec, int nId)
{
    if (!g_pEngineStringHost->GetStringReader()) {
        return false;
    }
    pVec->m_Memory.EnsureCapacity(0x4000);
    int nRes = g_pEngineStringHost->GetStringReader()->ReadString(nId, pVec->m_Memory.Base(), pVec->m_Memory.NumAllocated());
    if (nRes < 0) {
        return false;
    }
    if (nRes > 0) {
        pVec->m_Memory.EnsureCapacity(nRes);
        if (g_pEngineStringHost->GetStringReader()->ReadString(nId, pVec->m_Memory.Base(), pVec->m_Memory.NumAllocated()) < 0) {
            return false;
        }
    }
    int nLen = static_cast<int>(strlen(pVec->m_Memory.Base())) + 1;
    int nDelta = nLen - pVec->m_Size;
    if (nDelta > 0) {
        pVec->GrowAndZero(nDelta);
    } else if (nDelta < 0) {
        pVec->m_Size += nDelta;
    }
    return true;
}

// ============================================================================
// 6. server.dll:0x2a13a0 (751 B) — CMLBotManager::~CMLBotManager()
// ============================================================================
class IBotModelReleaser {
public:
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void ReleaseModel(void* pModel) {} // +0x18
};

struct CBotHostContainer {
    uint64_t m_ullHeader;
    IBotModelReleaser m_Releaser;
};
extern CBotHostContainer* g_pBotHostService;

class CExternalHashMap2A13A0 {
public:
    ~CExternalHashMap2A13A0(); // src: server.dll:0x1dd410
    uint64_t m_aMapStorage[0x58 / 8];
};
static_assert(sizeof(CExternalHashMap2A13A0) == 0x58, "CExternalHashMap2A13A0 size");

class CMLBotManager {
public:
    virtual ~CMLBotManager();

    uint64_t m_ullManagerState;                // +0x08
    CUtlVector<uint64_t> m_vecBotsA;           // +0x10..+0x27
    CUtlVector<uint64_t> m_vecBotsB;           // +0x28..+0x3f
    CUtlVector<uint64_t> m_vecBotsC;           // +0x40..+0x57
    CExternalHashMap2A13A0 m_mapModelsA;       // +0x58..+0xaf
    CUtlVector<uint64_t> m_vecAgents;          // +0xb0..+0xc7
    void* m_pActiveModel;                      // +0xc8
    uint64_t m_aModelMeta[(0xf8 - 0xd0) / 8];  // +0xd0..+0xf7
    CExternalHashMap2A13A0 m_mapModelsB;       // +0xf8..+0x14f
    CUtlHashMapLarge<int, int> m_mapSessions;  // +0x150..+0x1a7
};
static_assert(offsetof(CMLBotManager, m_vecBotsA) == 0x10, "m_vecBotsA");
static_assert(offsetof(CMLBotManager, m_mapModelsA) == 0x58, "m_mapModelsA");
static_assert(offsetof(CMLBotManager, m_vecAgents) == 0xb0, "m_vecAgents");
static_assert(offsetof(CMLBotManager, m_pActiveModel) == 0xc8, "m_pActiveModel");
static_assert(offsetof(CMLBotManager, m_mapModelsB) == 0xf8, "m_mapModelsB");
static_assert(offsetof(CMLBotManager, m_mapSessions) == 0x150, "m_mapSessions");

CMLBotManager::~CMLBotManager()
{
    if (m_pActiveModel) {
        g_pBotHostService->m_Releaser.ReleaseModel(m_pActiveModel);
    }
}

void ConstructWave28Entities(void* pMem)
{
    new (pMem) CLinkedEntity6E4FE0();
}
