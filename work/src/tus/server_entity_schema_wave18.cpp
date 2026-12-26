// src: server.dll SchemaVirtualClassOps Wave 18 (6 compare-chain 14.29.30148 funcs = 1,755 B):
//      0x8448e0 SchemaVirtualClassOps<CPushable> (309 B)
//      0x8107e0 SchemaVirtualClassOps<CPointCommentaryNode> (309 B)
//      0x43b1b0 SchemaVirtualClassOps<CEnvMicrophone> (297 B)
//      0x43f5f0 SchemaVirtualClassOps<CItem> (292 B)
//      0x98d480 SchemaVirtualClassOps<CVRHandModelOverride> (281 B)
//      0x7b8040 SchemaVirtualClassOps<CBaseVRHandAttachment> (267 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_io.h"
#include "source2/networkvar.h"
#include "source2/schemasystem/schema_class_binding.h"

struct CUtlSymbolLargeInit18 {
    const char* m_pString;
    CUtlSymbolLargeInit18() : m_pString(nullptr) {}
};

struct CHandleInit18 {
    int32_t m_Index;
    CHandleInit18() : m_Index(-1) {}
};

// ============================================================================
// Primary entity bases
// ============================================================================
class CBaseEntity {
public:
    CBaseEntity(); // src: server.dll:0x7cfa00
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseEntity() {}                                 // slot 1
    virtual void EntSlot2() {}
    virtual void EntSlot3() {}
    virtual void EntSlot4() {}
    virtual void EntSlot5() {}
    virtual void EntSlot6() {}
    virtual void EntSlot7() {}
    virtual void EntSlot8() {}
    virtual void EntSlot9() {}
    virtual void EntSlot10() {}
    virtual void EntSlot11() {}
    virtual void EntSlot12() {}
    virtual void EntSlot13() {}
    virtual void EntSlot14() {}
    virtual void EntSlot15() {}
    virtual void EntSlot16() {}
    virtual void EntSlot17() {}
    virtual void EntSlot18() {}
    virtual void EntSlot19() {}
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nIdx, ChangeAccessorFieldPathIndex_t path); // slot 20 (+0xa0)

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

class CPointEntity : public CBaseEntity {
};
static_assert(sizeof(CPointEntity) == 0x440, "CPointEntity size");

class CBaseModelEntity : public CBaseEntity {
public:
    CBaseModelEntity(); // src: server.dll:0x703570
    uint64_t m_aModelFields[(0x638 - 0x440) / 8];
};
static_assert(sizeof(CBaseModelEntity) == 0x638, "CBaseModelEntity size");

class CBaseAnimating : public CBaseModelEntity {
public:
    CBaseAnimating(); // src: server.dll:0x6f1f50
    uint64_t m_aAnimFields[(0x7a0 - 0x638) / 8];
};
static_assert(sizeof(CBaseAnimating) == 0x7a0, "CBaseAnimating size");

class IBreakableWithPropData {
public:
    virtual void BreakableSlot0() {}
};

class IPlayerPickupVPhysics {
public:
    virtual void PickupSlot0() {}
};

class CDefaultPlayerPickupVPhysics : public IPlayerPickupVPhysics {
};

// ============================================================================
// 1. server.dll:0x8448e0 (309 B) — CPushable
// ============================================================================
class CBreakable
    : public CBaseModelEntity
    , public IBreakableWithPropData
    , public CDefaultPlayerPickupVPhysics
{
public:
    int32_t m_nBreakableFlags;                       // +0x648
    CHandleInit18 m_hBreaker;                        // +0x64c
    uint64_t m_aBreakableMid[3];                     // +0x650..+0x667
    CUtlSymbolLargeInit18 m_iszSpawnObject;          // +0x668
    uint64_t m_aBreakableMid2[2];                    // +0x670..+0x67f
    CUtlSymbolLargeInit18 m_iszPropData;             // +0x680
    uint64_t m_ullBreakablePreIO;                    // +0x688
    CEntityIOOutput m_OnBreak;                       // +0x690..+0x6b7
    CEntityOutputTemplate<float> m_OnHealthChanged;  // +0x6b8..+0x6df
    uint64_t m_aBreakablePostIO[2];                  // +0x6e0..+0x6ef
    CUtlSymbolLargeInit18 m_iszBreakSound;           // +0x6f0
    CUtlSymbolLargeInit18 m_iszGibModel;             // +0x6f8
    uint64_t m_ullBreakableLast;                     // +0x700
    CHandleInit18 m_nPerformanceMode;                // +0x708

    CBreakable() {}
};
static_assert(sizeof(CBreakable) == 0x710, "CBreakable size");

class CPushable : public CBreakable {
public:
    CPushable() {}
};
static_assert(sizeof(CPushable) == 0x710, "CPushable size");

// ============================================================================
// 2. server.dll:0x8107e0 (309 B) — CPointCommentaryNode
// ============================================================================
class CPointCommentaryNode : public CBaseAnimating {
public:
    CUtlSymbolLargeInit18 m_iszPreCommands;      // +0x7a0
    CUtlSymbolLargeInit18 m_iszPostCommands;     // +0x7a8
    CUtlSymbolLargeInit18 m_iszCommentaryFile;   // +0x7b0
    CUtlSymbolLargeInit18 m_iszViewTarget;       // +0x7b8
    CHandleInit18 m_hViewTarget;                 // +0x7c0
    CHandleInit18 m_hViewTargetAngles;           // +0x7c4
    CUtlSymbolLargeInit18 m_iszViewPosition;     // +0x7c8
    CHandleInit18 m_hViewPosition;               // +0x7d0
    CHandleInit18 m_hViewPositionMover;          // +0x7d4
    float m_flStartTime;                         // +0x7d8
    float m_flDuration;                          // +0x7dc
    float m_flFinishedTime;                      // +0x7e0
    float m_flAbortedPlaybackAt;                 // +0x7e4
    float m_vecFinishOrigin[3];                  // +0x7e8..+0x7f3
    float m_vecOriginalAngles[3];                // +0x7f4..+0x7ff
    float m_vecFinishAngles[3];                  // +0x800..+0x80b
    float m_vecTeleportOrigin[3];                // +0x80c..+0x817
    CEntityIOOutput m_OnCommentaryStarted;       // +0x818..+0x83f
    CEntityIOOutput m_OnCommentaryStopped;       // +0x840..+0x867
    bool m_bActive;                              // +0x868
    int32_t m_nNodeNumber;                       // +0x86c
    CUtlSymbolLargeInit18 m_iszTitle;            // +0x870
    CUtlSymbolLargeInit18 m_iszSpeakers;         // +0x878

    CPointCommentaryNode()
        : m_bActive(false)
        , m_nNodeNumber(0)
    {}
};
static_assert(sizeof(CPointCommentaryNode) == 0x880, "CPointCommentaryNode size");

// ============================================================================
// 3. server.dll:0x43b1b0 (297 B) — CEnvMicrophone
// ============================================================================
class CEnvMicrophone : public CPointEntity {
public:
    int32_t m_nMicFlags;                         // +0x440
    CHandleInit18 m_hMeasureTarget;              // +0x444
    uint64_t m_aMicParams[2];                    // +0x448..+0x457
    CUtlSymbolLargeInit18 m_iszSpeakerName;      // +0x458
    CHandleInit18 m_hSpeaker;                    // +0x460
    int32_t m_nSpeakerFlags;                     // +0x464
    uint64_t m_ullMicSensitivity;                // +0x468
    CUtlSymbolLargeInit18 m_iszListenFilter;     // +0x470
    CHandleInit18 m_hListenFilter;               // +0x478
    int32_t m_nFilterFlags;                      // +0x47c
    CEntityOutputTemplate<float> m_SoundLevel;   // +0x480..+0x4a7
    CEntityIOOutput m_OnRoutedSound;             // +0x4a8..+0x4cf
    CEntityIOOutput m_OnHeardSound;              // +0x4d0..+0x4f7
    uint64_t m_aSoundSamples[33];                // +0x4f8..+0x5ff

    CEnvMicrophone() {}
};
static_assert(sizeof(CEnvMicrophone) == 0x600, "CEnvMicrophone size");

// ============================================================================
// 4. server.dll:0x43f5f0 (292 B) — CItem
// ============================================================================
class CItem
    : public CBaseAnimating
    , public CDefaultPlayerPickupVPhysics
{
public:
    CEntityIOOutput m_OnPlayerTouch;             // +0x7a8..+0x7cf
    bool m_bActivateWhenAtRest;                  // +0x7d0
    CEntityIOOutput m_OnCacheInteraction;        // +0x7d8..+0x7ff
    CEntityIOOutput m_OnGlovePulled;             // +0x800..+0x827
    CEntityIOOutput m_OnPlayerPickup;            // +0x828..+0x84f
    uint64_t m_aItemMid[3];                      // +0x850..+0x867
    bool m_bItemFlag;                            // +0x868
    uint64_t m_ullItemExtra;                     // +0x870

    CItem()
    {
        m_bActivateWhenAtRest = false;
        m_bItemFlag = false;
    }
};
static_assert(sizeof(CItem) == 0x878, "CItem size");

// ============================================================================
// 5 & 6. server.dll:0x7b8040 (267 B) — CBaseVRHandAttachment
//        server.dll:0x98d480 (281 B) — CVRHandModelOverride
// ============================================================================
class CBaseVRHandAttachment : public CBaseAnimating {
public:
    typedef CBaseVRHandAttachment ThisClass;

    CEntityIOOutput m_OnAttach;                  // +0x7a0..+0x7c7
    CEntityIOOutput m_OnDetach;                  // +0x7c8..+0x7ef
    CHandleInit18 m_hHand;                       // +0x7f0
    CNetworkVar(bool, m_bActive);                // +0x7f4

    CBaseVRHandAttachment()
        : m_bActive(false)
    {}
};
static_assert(sizeof(CBaseVRHandAttachment) == 0x7f8, "CBaseVRHandAttachment size");

class CVRHandModelOverride : public CBaseVRHandAttachment {
public:
    CVRHandModelOverride() {}
};
static_assert(sizeof(CVRHandModelOverride) == 0x7f8, "CVRHandModelOverride size");

// ============================================================================
// Explicit instantiations
// ============================================================================
template void* SchemaVirtualClassOps<CPushable>(int, void*, const void*);
template void* SchemaVirtualClassOps<CPointCommentaryNode>(int, void*, const void*);
template void* SchemaVirtualClassOps<CEnvMicrophone>(int, void*, const void*);
template void* SchemaVirtualClassOps<CItem>(int, void*, const void*);
template void* SchemaVirtualClassOps<CVRHandModelOverride>(int, void*, const void*);
template void* SchemaVirtualClassOps<CBaseVRHandAttachment>(int, void*, const void*);
