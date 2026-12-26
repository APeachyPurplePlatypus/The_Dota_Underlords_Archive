// src: server.dll Entity Destructors Wave 26 (5 canonical 14.29.30148 funcs = 3,131 B):
//      0x8c0020 CRagdollProp::~CRagdollProp (788 B)
//      0xa6c730 CTensorFlowSession::~CTensorFlowSession (677 B)
//      0x7e6f40 CBaseFlex::~CBaseFlex (676 B)
//      0x8de7d0 CBasePlayer::~CBasePlayer (567 B)
//      0x2542c0 CComponentDerived2542c0::~CComponentDerived2542c0 (423 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <new>
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

// ============================================================================
// Shared CUtlString wrapper matching server.dll:0xbdd1b0 (CUtlString::Purge)
// ============================================================================
class CServerUtlString {
public:
    void Purge(); // src: server.dll:0xbdd1b0
    ~CServerUtlString() {
        if (m_pString) {
            Purge();
        }
    }

    char* m_pString;
};
static_assert(sizeof(CServerUtlString) == 8, "CServerUtlString size");

class CBaseAnimating {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CBaseAnimating(); // src: server.dll:0x430b80

    uint64_t m_aAnimFields[(0x7a0 - 8) / 8];
};
static_assert(sizeof(CBaseAnimating) == 0x7a0, "CBaseAnimating size");

class CDefaultPlayerPickupVPhysics {
public:
    virtual void PickupSlot0() {}
};

// ============================================================================
// 1. server.dll:0x8c0020 (788 B) — CRagdollProp::~CRagdollProp()
// ============================================================================
class CRagdollSubObject {
public:
    ~CRagdollSubObject(); // src: server.dll:0x3de7f0
    uint64_t m_aSubFields[(0x7e8 - 0x7a8) / 8];
};
static_assert(sizeof(CRagdollSubObject) == 0x40, "CRagdollSubObject size");

class CRagdollProp : public CBaseAnimating, public CDefaultPlayerPickupVPhysics {
public:
    CRagdollSubObject m_RagdollSub;            // +0x7a8..+0x7e7
    CUtlVector<int32_t> m_vecBonePos;          // +0x7e8
    CUtlVector<int32_t> m_vecBoneRot;          // +0x800
    uint64_t m_aRagdollGapA[(0x870 - 0x818) / 8]; // +0x818..+0x86f
    CUtlVector<int32_t> m_vecPrevPos;          // +0x870
    CUtlVector<int32_t> m_vecPrevRot;          // +0x888
    uint64_t m_aRagdollGapB[(0x918 - 0x8a0) / 8]; // +0x8a0..+0x917
    CUtlVector<int32_t> m_vecExtraA;           // +0x918
    CUtlVector<int32_t> m_vecExtraB;           // +0x930
    uint64_t* m_pRagdollHandle;                // +0x948
    CServerUtlString m_strRagdollName;         // +0x950

    virtual ~CRagdollProp();
};
static_assert(offsetof(CRagdollProp, m_RagdollSub) == 0x7a8, "m_RagdollSub");
static_assert(offsetof(CRagdollProp, m_vecBonePos) == 0x7e8, "m_vecBonePos");
static_assert(offsetof(CRagdollProp, m_pRagdollHandle) == 0x948, "m_pRagdollHandle");
static_assert(offsetof(CRagdollProp, m_strRagdollName) == 0x950, "m_strRagdollName");

CRagdollProp::~CRagdollProp()
{
    delete m_pRagdollHandle;
}

// ============================================================================
// 2. server.dll:0xa6c730 (677 B) — CTensorFlowSession::~CTensorFlowSession()
// ============================================================================
struct TF_Session;
struct TF_Status;
struct TF_Graph;
struct TF_Tensor;
typedef void (*FnTF_DeleteSession)(TF_Session* pSession, TF_Status* pStatus);
typedef void (*FnTF_DeleteStatus)(TF_Status* pStatus);
typedef void (*FnTF_DeleteTensor)(TF_Tensor* pTensor);

extern FnTF_DeleteSession g_pfnTF_DeleteSession; // src: server.dll:0x12986f8
extern FnTF_DeleteStatus g_pfnTF_DeleteStatus;   // src: server.dll:0x12986c8
extern FnTF_DeleteTensor g_pfnTF_DeleteTensor;   // src: server.dll:0x1298708

class ITensorFlowSession {
public:
    virtual ~ITensorFlowSession() {}
};

class CTensorFlowSession : public ITensorFlowSession {
public:
    uint64_t m_ullSessionFlags;                // +0x08
    TF_Session* m_pSession;                    // +0x10
    TF_Status* m_pStatus;                      // +0x18
    TF_Graph* m_pGraph;                        // +0x20
    CUtlVector<void*> m_vecTensorMetaA;        // +0x28
    CUtlVector<TF_Tensor*> m_vecInputTensors;  // +0x40
    CUtlVector<void*> m_vecTensorMetaB;        // +0x58
    CUtlVector<TF_Tensor*> m_vecOutputTensors; // +0x70
    CUtlVector<void*> m_vecTensorMetaC;        // +0x88
    CServerUtlString m_strModelPath;           // +0xa0

    virtual ~CTensorFlowSession();
};
static_assert(offsetof(CTensorFlowSession, m_vecInputTensors) == 0x40, "m_vecInputTensors");
static_assert(offsetof(CTensorFlowSession, m_vecOutputTensors) == 0x70, "m_vecOutputTensors");
static_assert(offsetof(CTensorFlowSession, m_strModelPath) == 0xa0, "m_strModelPath");

CTensorFlowSession::~CTensorFlowSession()
{
    g_pfnTF_DeleteSession(m_pSession, m_pStatus);
    m_pSession = nullptr;
    m_pGraph = nullptr;
    g_pfnTF_DeleteStatus(m_pStatus);
    m_pStatus = nullptr;

    for (TF_Tensor* pTensor : m_vecInputTensors) {
        g_pfnTF_DeleteTensor(pTensor);
    }
    m_vecInputTensors.RemoveAll();

    for (TF_Tensor* pTensor : m_vecOutputTensors) {
        g_pfnTF_DeleteTensor(pTensor);
    }
    m_vecOutputTensors.RemoveAll();
}

// ============================================================================
// 3. server.dll:0x7e6f40 (676 B) — CBaseFlex::~CBaseFlex()
// ============================================================================
class CBaseAnimatingOverlay : public CBaseAnimating {
public:
    virtual ~CBaseAnimatingOverlay() {}
};
static_assert(sizeof(CBaseAnimatingOverlay) == 0x7a0, "CBaseAnimatingOverlay size");

struct CFlexChoreoItem {
    uint64_t m_aChoreoFields[12];
};
static_assert(sizeof(CFlexChoreoItem) == 0x60, "CFlexChoreoItem size");

class CFlexSceneEventVec {
public:
    void RemoveAllEvents(); // src: server.dll:0x813940
    void Purge() {
        RemoveAllEvents();
        m_Memory.Purge();
    }
    ~CFlexSceneEventVec() {
        Purge();
    }

    int32_t m_Size;
    uint32_t m_nReserved;
    CUtlMemory<int32_t> m_Memory;
};
static_assert(sizeof(CFlexSceneEventVec) == 0x18, "CFlexSceneEventVec size");

class CBaseFlex : public CBaseAnimatingOverlay {
public:
    CUtlVector<int32_t> m_vecFlexWeights;        // +0x7a0
    uint64_t m_aFlexGap[2];                      // +0x7b8..+0x7c7
    CUtlVector<CFlexChoreoItem*> m_vecChoreo;    // +0x7c8
    CFlexSceneEventVec m_SceneEvents;            // +0x7e0
    uint64_t m_aFlexMid[2];                      // +0x7f8..+0x807
    CUtlVector<int32_t> m_vecFlexControllers;    // +0x808

    virtual ~CBaseFlex();
};
static_assert(offsetof(CBaseFlex, m_vecChoreo) == 0x7c8, "m_vecChoreo");
static_assert(offsetof(CBaseFlex, m_SceneEvents) == 0x7e0, "m_SceneEvents");
static_assert(offsetof(CBaseFlex, m_vecFlexControllers) == 0x808, "m_vecFlexControllers");

CBaseFlex::~CBaseFlex()
{
    m_SceneEvents.RemoveAllEvents();
    m_vecChoreo.PurgeAndDeleteElements();
}

// ============================================================================
// 4. server.dll:0x8de7d0 (567 B) — CBasePlayer::~CBasePlayer()
// ============================================================================
class CBaseCombatCharacter {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CBaseCombatCharacter(); // src: server.dll:0x7ba4f0

    uint64_t m_aCombatFields[(0xbf0 - 8) / 8];
};
static_assert(sizeof(CBaseCombatCharacter) == 0xbf0, "CBaseCombatCharacter size");

class CPlayerState {
public:
    virtual ~CPlayerState() {}
    uint64_t m_aStateFields[(0x180 - 8) / 8];
};
static_assert(sizeof(CPlayerState) == 0x180, "CPlayerState size");

class CPlayerSubE60 {
public:
    ~CPlayerSubE60(); // src: server.dll:0x906b80
    uint64_t m_aSubE60Fields[(0x158) / 8];
};
static_assert(sizeof(CPlayerSubE60) == 0x158, "CPlayerSubE60 size");

class CUserCmd {
public:
    virtual ~CUserCmd() {}
    uint64_t m_aUserCmdFields[(0x4c8 - 8) / 8];
};
static_assert(sizeof(CUserCmd) == 0x4c8, "CUserCmd size");

class IPlayerInfo {
public:
    virtual void PlayerInfoSlot0() {}
};

class IBotController {
public:
    virtual void BotSlot0() {}
};

class CPlayerInfo : public IBotController, public IPlayerInfo {
public:
    virtual ~CPlayerInfo() {}
    uint64_t m_aPlayerInfoFields[(0x70 - 16) / 8];
};
static_assert(sizeof(CPlayerInfo) == 0x70, "CPlayerInfo size");

class CBasePlayer : public CBaseCombatCharacter {
public:
    CUtlVector<int32_t> m_vecPlayerA;             // +0xbf0
    uint64_t m_aPlayerGapA[(0xca8 - 0xc08) / 8];  // +0xc08..+0xca7
    CUtlVector<int32_t> m_vecPlayerB;             // +0xca8
    uint64_t m_ullPlayerGapB;                     // +0xcc0
    CUtlVector<int32_t> m_vecPlayerC;             // +0xcc8
    CPlayerState pl;                              // +0xce0..+0xe5f
    CPlayerSubE60 m_SubE60;                       // +0xe60..+0xfb7
    CUserCmd m_LastCmd;                           // +0xfb8..+0x147f
    CPlayerInfo m_PlayerInfo;                     // +0x1480..+0x14ef
    CUtlVector<int32_t> m_vecPlayerD;             // +0x14f0

    virtual ~CBasePlayer();

    uint8_t m_aUnnamedTail[0x1510 - 0x1508]; // +0x1508; src: size passed to operator delete at server.dll:0x8de790
};
static_assert(offsetof(CBasePlayer, pl) == 0xce0, "CBasePlayer::pl");
static_assert(offsetof(CBasePlayer, m_SubE60) == 0xe60, "CBasePlayer::m_SubE60");
static_assert(offsetof(CBasePlayer, m_LastCmd) == 0xfb8, "CBasePlayer::m_LastCmd");
static_assert(offsetof(CBasePlayer, m_PlayerInfo) == 0x1480, "CBasePlayer::m_PlayerInfo");
static_assert(offsetof(CBasePlayer, m_vecPlayerD) == 0x14f0, "CBasePlayer::m_vecPlayerD");

CBasePlayer::~CBasePlayer() {}

// ============================================================================
// 5. server.dll:0x2542c0 (423 B) — CComponentDerived2542c0
// ============================================================================
class CBaseComponent2542c0 {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CBaseComponent2542c0(); // src: server.dll:0x0b69f0

    uint64_t m_aCompFields[(0x578 - 8) / 8];
};
static_assert(sizeof(CBaseComponent2542c0) == 0x578, "CBaseComponent2542c0 size");

class CComponentDerived2542c0 : public CBaseComponent2542c0 {
public:
    CUtlVector<int32_t> m_vecCompA;             // +0x578
    CUtlVector<int32_t> m_vecCompB;             // +0x590
    CUtlVector<CServerUtlString> m_vecStrings;  // +0x5a8

    virtual ~CComponentDerived2542c0() = default;
};
static_assert(offsetof(CComponentDerived2542c0, m_vecStrings) == 0x5a8, "m_vecStrings");

void ConstructWave26Entities(void* pMem)
{
    new (pMem) CComponentDerived2542c0();
}
