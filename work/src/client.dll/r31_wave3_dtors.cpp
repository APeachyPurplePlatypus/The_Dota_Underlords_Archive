#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlstring.h"

extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(void* pCallback);

// src: RTTI .?AVCDAC_DB_Page_Challenge_World_Map@@ / .?AVCUI_Page@@ (client.dll:0x0a65e0)
struct CMapSub_0ba530 {
    uint64_t m_aFields[5];
    ~CMapSub_0ba530();
};

struct CMapRegion_0ba7a0 {
    uint64_t m_aFields[8];
    ~CMapRegion_0ba7a0();
};

extern void FreeBlock_acbeb0(void* pBlock, int nAlign);

struct CMapTableHolder_0a65e0 {
    void* m_pBlock;
};

class CUI_Base_0a65e0 {
public:
    virtual ~CUI_Base_0a65e0();
    uint64_t m_aPageFields[12];
};

class CUI_Page : public CUI_Base_0a65e0 {
public:
    ~CUI_Page() override {}
};

class CDAC_DB_Page_Challenge_World_Map : public CUI_Page {
public:
    ~CDAC_DB_Page_Challenge_World_Map() override;

    CMapSub_0ba530 m_sub68;
    uint64_t m_aMidFields[53];
    CMapRegion_0ba7a0 m_region238;
    CUtlVector<uint64_t> m_vec278;
    CMapSub_0ba530 m_sub290;
    CMapSub_0ba530 m_sub2b8;
    CMapTableHolder_0a65e0 m_tableHolder2e0;
    uint64_t m_aPostTable[2];
    CUtlVector<uint64_t> m_vec2f8;
    uint64_t m_aGapFields[4];
    CUtlVector<uint64_t> m_vec330;
};
static_assert(offsetof(CDAC_DB_Page_Challenge_World_Map, m_sub68) == 0x68, "m_sub68");
static_assert(offsetof(CDAC_DB_Page_Challenge_World_Map, m_region238) == 0x238, "m_region238");
static_assert(offsetof(CDAC_DB_Page_Challenge_World_Map, m_vec278) == 0x278, "m_vec278");
static_assert(offsetof(CDAC_DB_Page_Challenge_World_Map, m_sub290) == 0x290, "m_sub290");
static_assert(offsetof(CDAC_DB_Page_Challenge_World_Map, m_sub2b8) == 0x2b8, "m_sub2b8");
static_assert(offsetof(CDAC_DB_Page_Challenge_World_Map, m_tableHolder2e0) == 0x2e0, "m_tableHolder2e0");
static_assert(offsetof(CDAC_DB_Page_Challenge_World_Map, m_vec2f8) == 0x2f8, "m_vec2f8");
static_assert(offsetof(CDAC_DB_Page_Challenge_World_Map, m_vec330) == 0x330, "m_vec330");

CDAC_DB_Page_Challenge_World_Map::~CDAC_DB_Page_Challenge_World_Map() {
    if (m_tableHolder2e0.m_pBlock) {
        FreeBlock_acbeb0(m_tableHolder2e0.m_pBlock, 0x328);
    }
}

// src: guess - single-element query wrapper using CUtlVectorFixedGrowable (client.dll:0x1b8610)
class IQuerySystem_1b8610 {
public:
    virtual void v00();
    virtual void QuerySingle(uint64_t nArg2, uint64_t nArg3, CUtlVectorFixedGrowable<void*, 1>* pIn, CUtlVectorFixedGrowable<void*, 1>* pOut);
};

void* QuerySingle_1b8610(IQuerySystem_1b8610* pSys, uint64_t nArg2, uint64_t nArg3, void* pInput) {
    CUtlVectorFixedGrowable<void*, 1> vecIn;
    vecIn.m_Size = 1;
    vecIn.m_Memory.m_pMemory[0] = pInput;
    CUtlVectorFixedGrowable<void*, 1> vecOut;
    pSys->QuerySingle(nArg2, nArg3, &vecIn, &vecOut);
    return (vecOut.Count() == 1) ? vecOut[0] : nullptr;
}

// src: RTTI .?AVCDACDialogVariableHandlers@@ .?AVCGameEventListener@@ .?AVIGameEventListener2@@ .?AVISharedObjectListener@GCSDK@@ (client.dll:0x0e5960)
namespace GCSDK {
class ISharedObjectListener {
public:
    virtual ~ISharedObjectListener() {}
};
} // namespace GCSDK

class CCallbackBase {
public:
    virtual ~CCallbackBase() {}
    uint8_t m_nCallbackFlags;
    uint8_t m_nReserved[3];
    int32_t m_iCallback;
};

template <int N>
class CCallbackImpl : public CCallbackBase {
public:
    ~CCallbackImpl() override {
        if ((m_nCallbackFlags & 1) != 0) {
            SteamAPI_UnregisterCallback(this);
        }
    }
    uint64_t m_aCallbackState[N / 8];
};

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class IGameEventManager2_0e5960 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void RemoveListener(IGameEventListener2* pListener); // slot 5 (+0x28)
};

extern IGameEventManager2_0e5960* g_pGameEventManager_118d6a0;

class CGameEventListener : public IGameEventListener2 {
public:
    ~CGameEventListener() override {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager_118d6a0) {
                g_pGameEventManager_118d6a0->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }
    bool m_bRegisteredForEvents;
    uint8_t m_nListenerFlags;
    uint16_t m_nListenerSeq;
    uint32_t m_nListenerTag;
};

struct CSharedObjectCache_0e5960 {
    uint64_t m_aCacheSlots[6];
    void UnregisterListener_a938d0(GCSDK::ISharedObjectListener* pListener);
};

extern CSharedObjectCache_0e5960* g_pSOCache_118fd00;

struct CDialogVarEntry_0e5960 {
    uint64_t m_nKey;
    CUtlString m_strValue;
};

struct CDialogVarMap_0b8940 {
    uint64_t m_aMapFields[11];
    ~CDialogVarMap_0b8940();
};

class CDACDialogVariableHandlers : public CGameEventListener, public GCSDK::ISharedObjectListener {
public:
    ~CDACDialogVariableHandlers() override;

    CCallbackImpl<16> m_callback;
    uint64_t m_nHandlerFlags;
    CDialogVarMap_0b8940 m_map40;
    CUtlVector<CDialogVarEntry_0e5960> m_vec98;
    CUtlVector<CDialogVarEntry_0e5960> m_vecB0;
};
static_assert(offsetof(CDACDialogVariableHandlers, m_callback) == 0x18, "m_callback");
static_assert(offsetof(CDACDialogVariableHandlers, m_map40) == 0x40, "m_map40");
static_assert(offsetof(CDACDialogVariableHandlers, m_vec98) == 0x98, "m_vec98");
static_assert(offsetof(CDACDialogVariableHandlers, m_vecB0) == 0xb0, "m_vecB0");

CDACDialogVariableHandlers::~CDACDialogVariableHandlers() {
    g_pSOCache_118fd00->UnregisterListener_a938d0(this);
}
