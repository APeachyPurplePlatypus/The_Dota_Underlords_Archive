// src: RTTI (.?AVCEconItem@@, .?AVIEconItemInterface@@, .?AVCSharedObject@GCSDK@@,
//      .?AVCUI_Canvas@@, .?AVCLoopModeGame@@, .?AV?$CConCommandMemberAccessor@VCLoopModeGame@@@@,
//      .?AVCEconItemSystem@@, .?AVCDACItemSchema@@, .?AVCGameEventListener@@, .?AVIGameEventListener2@@)
// client.dll r45 ??_G batch 4 (5 functions, 1,191 B, build 552)
//   0x8e2530 (288 B) - CEconItem::??_G
//   0x93a5e0 (272 B) - CUI_Canvas::??_G
//   0x73a080 (260 B) - CLoopModeGame::??_G
//   0x918ca0 (220 B) - CDACItemSystem::??_G
//   0x918d80 (151 B) - CEconItemSystem::??_G

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

extern "C" {
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int nChannel, int nSeverity); // src: tier0.dll
__declspec(dllimport) int LoggingSystem_Log(int nChannel, int nSeverity, const char* pFmt, ...); // src: tier0.dll
}

// ============================================================================
// 1. CEconItem (client.dll:0x8e2530, 288 B, sizeof=0x50)
// ============================================================================
class ISchemaAttributeTypeMinimal {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void UnloadByteAttributedValue(void* pVal); // slot 8 (+0x40)
};

struct EconAttrDefEntry {
    uint8_t m_Opaque00[0x10];            // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque attr def prefix
    ISchemaAttributeTypeMinimal* m_pType; // +0x10
    uint8_t m_Opaque18[0x48];            // +0x18..+0x60 // RULE-EXCEPTION: filler-member, opaque attr def tail
};
static_assert(sizeof(EconAttrDefEntry) == 0x60, "EconAttrDefEntry size");

struct EconAttrMapNode {
    int32_t m_Left;          // +0x00
    int32_t m_Right;         // +0x04
    int32_t m_Parent;        // +0x08
    int32_t m_Tag;           // +0x0c
    int32_t m_Key;           // +0x10
    int32_t m_Pad14;         // +0x14 // RULE-EXCEPTION: filler-member, alignment
    EconAttrDefEntry m_Elem; // +0x18
};
static_assert(sizeof(EconAttrMapNode) == 0x78, "EconAttrMapNode size");

struct EconAttrMap {
    uint8_t m_Opaque00[0x10];     // +0x00..+0x10 // RULE-EXCEPTION: filler-member, less func / allocator header
    EconAttrMapNode* m_pMemory;   // +0x10
    int32_t m_nAllocationCount;   // +0x18
    int32_t m_nGrowSize;          // +0x1c
    int32_t m_Root;               // +0x20
    int32_t m_NumElements;        // +0x24
    int32_t m_FirstFree;          // +0x28
    int32_t m_LastAlloc;          // +0x2c

    int32_t Find(int32_t key) const {
        int32_t current = m_Root;
        while (current != -1) {
            if (key < m_pMemory[current].m_Key) {
                current = m_pMemory[current].m_Left;
            } else if (m_pMemory[current].m_Key < key) {
                current = m_pMemory[current].m_Right;
            } else {
                break;
            }
        }
        return current;
    }

    bool IsValidIndex(int32_t i) const {
        if (i < 0 || i >= m_nAllocationCount || i > m_LastAlloc) {
            return false;
        }
        return m_pMemory[i].m_Left != i;
    }

    const EconAttrDefEntry* GetAttributeDefinition(int32_t defIndex) const {
        int32_t i = Find(defIndex);
        return IsValidIndex(i) ? &m_pMemory[i].m_Elem : nullptr;
    }
};

struct CEconItemSchemaForItem {
    uint8_t m_Opaque00[0x198];     // +0x00..+0x198 // RULE-EXCEPTION: filler-member, opaque schema prefix
    EconAttrMap m_mapAttributes;   // +0x198
};
static_assert(offsetof(CEconItemSchemaForItem, m_mapAttributes) + offsetof(EconAttrMap, m_pMemory) == 0x1a8, "m_pMemory");
static_assert(offsetof(CEconItemSchemaForItem, m_mapAttributes) + offsetof(EconAttrMap, m_Root) == 0x1b8, "m_Root");
static_assert(offsetof(CEconItemSchemaForItem, m_mapAttributes) + offsetof(EconAttrMap, m_LastAlloc) == 0x1c4, "m_LastAlloc");

CEconItemSchemaForItem* GetItemSchemaForEconItem(); // src: client.dll:0x918b80

struct CEconItemCustomData {
    uint8_t m_Opaque00[0x38]; // +0x00..+0x38 // RULE-EXCEPTION: filler-member, opaque custom attr data
    ~CEconItemCustomData();   // src: client.dll:0x8e2650
};
static_assert(sizeof(CEconItemCustomData) == 0x38, "CEconItemCustomData size");

namespace GCSDK {
class CSharedObject {
public:
    virtual ~CSharedObject() {}
};
} // namespace GCSDK

class IEconItemInterface {
public:
    virtual ~IEconItemInterface() {}
};

class CEconItem : public GCSDK::CSharedObject, public IEconItemInterface {
public:
    virtual ~CEconItem();

    uint8_t m_Opaque10[0x21];      // +0x10..+0x31 // RULE-EXCEPTION: filler-member, opaque item fields
    uint8_t m_unAttrFlags;         // +0x31
    uint8_t m_Opaque32[0x06];      // +0x32..+0x38 // RULE-EXCEPTION: filler-member, alignment
    uint16_t m_unDefIndex;         // +0x38
    uint8_t m_Opaque3a[0x06];      // +0x3a..+0x40 // RULE-EXCEPTION: filler-member, alignment
    uint64_t m_Value;              // +0x40
    CEconItemCustomData* m_pCustom; // +0x48
};
static_assert(offsetof(CEconItem, m_unAttrFlags) == 0x31, "m_unAttrFlags");
static_assert(offsetof(CEconItem, m_unDefIndex) == 0x38, "m_unDefIndex");
static_assert(offsetof(CEconItem, m_Value) == 0x40, "m_Value");
static_assert(offsetof(CEconItem, m_pCustom) == 0x48, "m_pCustom");
static_assert(sizeof(CEconItem) == 0x50, "CEconItem size");

CEconItem::~CEconItem() {
    if (m_unAttrFlags & 2) {
        CEconItemSchemaForItem* pSchema = GetItemSchemaForEconItem();
        const EconAttrDefEntry* pAttrDef = pSchema->m_mapAttributes.GetAttributeDefinition(m_unDefIndex);
        pAttrDef->m_pType->UnloadByteAttributedValue(&m_Value);
    }
    if (m_pCustom) {
        delete m_pCustom;
    }
}

// ============================================================================
// 2. CUI_Canvas (client.dll:0x93a5e0, 272 B, sizeof=0x50)
// ============================================================================
struct CanvasNode {
    virtual ~CanvasNode();
    CanvasNode* m_pNext; // +0x08
};

struct CanvasRefCounted {
    virtual ~CanvasRefCounted();
    virtual bool OnZeroRefCount(); // slot 1 (+0x08)
    volatile long m_nRefCount; // +0x08 // volatile: interlocked atomic refcount (lock xadd at client.dll:0x93a647)
};

class CCanvasEventDispatcher {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void* GetEventBus(); // slot 28 (+0xe0)
};

extern CCanvasEventDispatcher* g_pCanvasEventDispatcher; // src: client.dll:0x111bed8
extern uint8_t g_CanvasEventIdSymbol;                    // src: client.dll:0x1074230
void* ResolveCanvasEventId(void* pSymbol);               // src: client.dll:0xbf59d0

class CUI_Canvas;
struct CanvasDelegate {
    CUI_Canvas* m_pObj;
    void (*m_pMethod)(CUI_Canvas*);
};
void UnregisterCanvasEvent(void* pBus, const CanvasDelegate* pDelegate, void* pEventId); // src: client.dll:0x123230

class CUI_CanvasBase {
public:
    virtual ~CUI_CanvasBase(); // src: client.dll:0xb60f60
    uint8_t m_Opaque08[0x28];  // +0x08..+0x30 // RULE-EXCEPTION: filler-member, opaque base prefix
};

class CUI_Canvas : public CUI_CanvasBase {
public:
    virtual ~CUI_Canvas();
    static void OnCanvasEvent(CUI_Canvas* pThis); // src: client.dll:0x93a6f0

    CanvasRefCounted* m_pRef; // +0x30
    CanvasNode* m_pHead;      // +0x38
    CanvasNode** m_ppTail;    // +0x40
    bool m_bDirty;            // +0x48
};
static_assert(offsetof(CUI_Canvas, m_pRef) == 0x30, "m_pRef");
static_assert(offsetof(CUI_Canvas, m_pHead) == 0x38, "m_pHead");
static_assert(offsetof(CUI_Canvas, m_ppTail) == 0x40, "m_ppTail");
static_assert(offsetof(CUI_Canvas, m_bDirty) == 0x48, "m_bDirty");
static_assert(sizeof(CUI_Canvas) == 0x50, "CUI_Canvas size");

CUI_Canvas::~CUI_Canvas() {
    CanvasNode* pNode = m_pHead;
    m_pHead = nullptr;
    while (pNode) {
        CanvasNode* pNext = pNode->m_pNext;
        delete pNode;
        pNode = pNext;
    }
    m_ppTail = &m_pHead;
    m_bDirty = true;

    CanvasRefCounted* pRef = m_pRef;
    if (_InterlockedDecrement(&pRef->m_nRefCount) == 0) {
        if (pRef->OnZeroRefCount()) {
            delete pRef;
        }
    }
    m_pRef = nullptr;

    if (g_pCanvasEventDispatcher) {
        void* pEventId = ResolveCanvasEventId(&g_CanvasEventIdSymbol);
        void* pBus = g_pCanvasEventDispatcher->GetEventBus();
        CanvasDelegate del = { this, &CUI_Canvas::OnCanvasEvent };
        UnregisterCanvasEvent(pBus, &del, pEventId);
    }
}

// ============================================================================
// 3. CLoopModeGame (client.dll:0x73a080, 260 B, sizeof=0x4a0)
// ============================================================================
class ILoopMode {
public:
    virtual void ILoopMode_Slot0();
    uint64_t m_Opaque08; // +0x08 // RULE-EXCEPTION: filler-member, opaque base field
};

class IGameLoopMode {
public:
    virtual void IGameLoopMode_Slot0();
};

class IConCommandCallbackBase {
public:
    virtual void Callback_Slot0();
};

class IConCommandCompletionBase {
public:
    virtual void Completion_Slot0();
};

class CConCommandBaseMinimal {
public:
    virtual ~CConCommandBaseMinimal(); // src: client.dll:0xbf97a0
    void Unregister();                 // src: client.dll:0xbfadb0
    uint8_t m_Opaque08[0x58];          // +0x08..+0x60 // RULE-EXCEPTION: filler-member, opaque ConCommand body
};

template <class T>
class CConCommandMemberAccessor : public CConCommandBaseMinimal,
                                  public IConCommandCallbackBase,
                                  public IConCommandCompletionBase {
public:
    virtual ~CConCommandMemberAccessor() {
        Unregister();
    }
    uint8_t m_Opaque70[0x28]; // +0x70..+0x98 // RULE-EXCEPTION: filler-member, opaque accessor tail
};
static_assert(sizeof(CConCommandMemberAccessor<int>) == 0x98, "accessor size");

class ILoopModeSubB8 {
public:
    virtual void v00();
    virtual void Release(const char* pReason); // slot 1 (+0x08)
};

class ILoopModeSub468 {
public:
    virtual void v00();
    virtual void v01();
    virtual void Release(); // slot 2 (+0x10)
};

struct LoopModeSubD0 {
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque subobject
    ~LoopModeSubD0();         // src: client.dll:0x08fea0
};

class CLoopModeGame;
extern CLoopModeGame* g_pLoopModeGame; // src: client.dll:0x118dae0
extern int g_nLogChannelLoopMode;      // src: client.dll:0x115ac8c

class CLoopModeGame : public ILoopMode, public IGameLoopMode {
public:
    virtual ~CLoopModeGame();

    uint64_t m_Opaque18;                          // +0x18 // RULE-EXCEPTION: filler-member, opaque prefix
    CConCommandMemberAccessor<CLoopModeGame> m_Cmd20; // +0x20
    ILoopModeSubB8* m_pSubB8;                     // +0xb8
    uint8_t m_OpaqueC0[0x10];                     // +0xc0..+0xd0 // RULE-EXCEPTION: filler-member, opaque mid
    LoopModeSubD0 m_SubD0;                        // +0xd0
    uint8_t m_OpaqueE0[0x388];                    // +0xe0..+0x468 // RULE-EXCEPTION: filler-member, opaque body
    ILoopModeSub468* m_pSub468;                   // +0x468
    uint8_t m_Opaque470[0x30];                    // +0x470..+0x4a0 // RULE-EXCEPTION: filler-member, opaque tail
};
static_assert(offsetof(CLoopModeGame, m_Cmd20) == 0x20, "m_Cmd20");
static_assert(offsetof(CLoopModeGame, m_pSubB8) == 0xb8, "m_pSubB8");
static_assert(offsetof(CLoopModeGame, m_SubD0) == 0xd0, "m_SubD0");
static_assert(offsetof(CLoopModeGame, m_pSub468) == 0x468, "m_pSub468");
static_assert(sizeof(CLoopModeGame) == 0x4a0, "CLoopModeGame size");

CLoopModeGame::~CLoopModeGame() {
    g_pLoopModeGame = nullptr;
    if (m_pSubB8) {
        m_pSubB8->Release("--CLoopModeGame::~CLoopModeGame");
        m_pSubB8 = nullptr;
    }
    if (m_pSub468) {
        m_pSub468->Release();
        m_pSub468 = nullptr;
    }
    if (LoggingSystem_IsChannelEnabled(g_nLogChannelLoopMode, 0)) {
        LoggingSystem_Log(g_nLogChannelLoopMode, 0, "%s:  CLoopModeGame destructed\n", "CL");
    }
}

// ============================================================================
// 4 & 5. CEconItemSystem (client.dll:0x918d80, 151 B, sizeof=0x730)
//        CDACItemSystem  (client.dll:0x918ca0, 220 B, sizeof=0x740)
// ============================================================================
class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class IGameEventManager2Minimal {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04();
    virtual void RemoveListener(IGameEventListener2* pListener); // slot 5 (+0x28)
};

extern IGameEventManager2Minimal* g_pGameEventManager2; // src: client.dll:0x118d6a0

class CGameEventListener : public IGameEventListener2 {
public:
    ~CGameEventListener() {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager2) {
                g_pGameEventManager2->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }
    bool m_bRegisteredForEvents; // +0x08
};

struct SchemaSubPartA {
    ~SchemaSubPartA();        // src: client.dll:0x666330
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque schema subobject
};

struct SchemaSubPartB {
    ~SchemaSubPartB();        // src: client.dll:0x0b8940
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque schema subobject
};

class CDACItemSchemaBase {
public:
    ~CDACItemSchemaBase(); // src: client.dll:0x666330
    virtual void v00() {}
    virtual void v01() {} virtual void v02() {} virtual void v03() {} virtual void v04() {}
    virtual void v05() {} virtual void v06() {} virtual void v07() {} virtual void v08() {}
    virtual void v09() {} virtual void v10() {} virtual void v11() {} virtual void v12() {}
    virtual void v13() {} virtual void v14() {} virtual void v15() {} virtual void v16() {}
    virtual void v17() {} virtual void v18() {} virtual void v19() {} virtual void v20() {}
    virtual void v21() {} virtual void v22() {} virtual void v23() {} virtual void v24() {}
    virtual void v25() {} virtual void v26() {} virtual void v27() {} virtual void v28() {}
    virtual void v29() {} virtual void v30() {} virtual void v31() {} virtual void v32() {}
    virtual void v33() {} virtual void v34() {} virtual void v35() {} virtual void v36() {}
    virtual void v37() {} virtual void v38() {} virtual void v39() {} virtual void v40() {}
    virtual void v41() {} virtual void v42() {} virtual void v43() {} virtual void v44() {}
    virtual void v45() {} virtual void v46() {} virtual void v47() {} virtual void v48() {}
    virtual void v49() {} virtual void v50() {} virtual void v51() {} virtual void v52() {}
    virtual void v53() {} virtual void v54() {} virtual void v55() {} virtual void v56() {}
    virtual void v57() {} virtual void v58() {} virtual void v59() {} virtual void v60() {}
    virtual void v61() {} virtual void v62() {} virtual void v63() {}
    virtual void DestroyDefaultItemDef(void* pDef) { (void)pDef; } // slot 64 (+0x200) -> client.dll:0x666f10
};

class CDACItemSchema : public CDACItemSchemaBase {
public:
    void CleanupBeforeBase();               // src: client.dll:0x9079b0
    void CleanupMid();                      // src: client.dll:0x667150
    void DestroyDefaultItemDef(void* pDef) override;

    void ClearDefaultDef() {
        if (m_pDefaultItemDefinition) {
            this->DestroyDefaultItemDef(m_pDefaultItemDefinition);
            m_pDefaultItemDefinition = nullptr;
        }
    }

    ~CDACItemSchema() {
        ClearDefaultDef();
        CleanupMid();
    }

    uint8_t m_Opaque08[0x188];              // +0x08..+0x190 // RULE-EXCEPTION: filler-member, opaque schema body
    void* m_pDefaultItemDefinition;         // +0x190
    uint8_t m_Opaque198[0x528];             // +0x198..+0x6c0 // RULE-EXCEPTION: filler-member, opaque schema body
    SchemaSubPartB m_SubB;                  // +0x6c0 (0x0b8940)
    uint8_t m_Opaque6d0[0x58];              // +0x6d0..+0x728 // RULE-EXCEPTION: filler-member, opaque schema tail
};
static_assert(offsetof(CDACItemSchema, m_pDefaultItemDefinition) == 0x190, "m_pDefaultItemDefinition");
static_assert(offsetof(CDACItemSchema, m_SubB) == 0x6c0, "m_SubB");
static_assert(sizeof(CDACItemSchema) == 0x728, "CDACItemSchema size");

class CEconItemSystem {
public:
    CEconItemSystem();
    virtual ~CEconItemSystem() {
        m_Schema.CleanupBeforeBase();
    }
    CDACItemSchema m_Schema; // +0x08
};
static_assert(sizeof(CEconItemSystem) == 0x730, "CEconItemSystem size");

CEconItemSystem::CEconItemSystem() {}

class CDACItemSystem : public CEconItemSystem {
public:
    CDACItemSystem();
    virtual ~CDACItemSystem() = default;
    CGameEventListener m_EventListener; // +0x730
};
static_assert(offsetof(CDACItemSystem, m_EventListener) == 0x730, "m_EventListener");
static_assert(sizeof(CDACItemSystem) == 0x740, "CDACItemSystem size");

CDACItemSystem::CDACItemSystem() {}
