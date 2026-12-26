// src: server.dll SchemaClassOps Wave 14 (/GL LTCG, 2 canonical 14.29.30148 funcs = 1,356 B):
//      0x994e50 SchemaVirtualValueClassDeleteOpsWithFieldTypes<CAttributeContainer> (724 B)
//      0x426e10 SchemaVirtualValueClassDeleteOpsWithFieldTypes<CBaseAnimatingOverlayController> (632 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /GL /Iwork/include

#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/networkvar.h"
#include "source2/schemasystem/schema_class_binding.h"
#include "source2/tier1/utlvector.h"

struct CHandleInit14L {
    int32_t m_Index;
    CHandleInit14L() : m_Index(-1) {}
};

struct Int32ZeroInit14L {
    int32_t m_Val;
    Int32ZeroInit14L() : m_Val(0) {}
};

extern void* g_pNetworkStateChainEntity14L; // src: server.dll:0x1253818

struct CNetworkChainEntityRef14L {
    void* m_pEntity;
    CNetworkChainEntityRef14L() : m_pEntity(nullptr)
    {
        if (g_pNetworkStateChainEntity14L) {
            m_pEntity = g_pNetworkStateChainEntity14L;
        }
    }
};
static_assert(sizeof(CNetworkChainEntityRef14L) == 8, "CNetworkChainEntityRef14L size");

struct CNetworkVectorHelper14L {
    void* m_pOwner;
    void (*m_pfnCallback)(void*);
};
static_assert(sizeof(CNetworkVectorHelper14L) == 0x10, "CNetworkVectorHelper14L size");

struct CNetworkFieldPath14L {
    uint64_t m_aInline[2]; // +0x00..+0x0f
    int16_t m_nCount;      // +0x10
    bool m_bReadOnly;      // +0x12
    CNetworkFieldPath14L() : m_nCount(0), m_bReadOnly(false) {}
};
static_assert(sizeof(CNetworkFieldPath14L) == 0x18, "CNetworkFieldPath14L size");

struct CAnimationLayer14L {
    uint64_t m_aData[0xb0 / 8];
};
static_assert(sizeof(CAnimationLayer14L) == 0xb0, "CAnimationLayer14L size");

struct CAttributeManagerCachedFloat14L {
    uint64_t m_aData[3];
};
static_assert(sizeof(CAttributeManagerCachedFloat14L) == 0x18, "CAttributeManagerCachedFloat14L size");

template <typename T>
class CServerNetworkUtlVector14L {
public:
    Int32ZeroInit14L m_Size;            // +0x00
    CUtlMemory<T> m_Memory;             // +0x08..+0x17
    CNetworkChainEntityRef14L m_Chain;  // +0x18
    CNetworkVectorHelper14L* m_pHelper; // +0x20
    CNetworkFieldPath14L m_FieldPath;   // +0x28..+0x3f
    bool m_bInCallback;                 // +0x40
    bool m_bExtraFlag;                  // +0x41

    CServerNetworkUtlVector14L()
        : m_pHelper(nullptr)
        , m_bInCallback(false)
        , m_bExtraFlag(false)
    {}

    CServerNetworkUtlVector14L& operator=(const CServerNetworkUtlVector14L& src);
};
static_assert(sizeof(CServerNetworkUtlVector14L<CAnimationLayer14L>) == 0x48, "CServerNetworkUtlVector14L size");

template <typename T>
struct CSchemaUtlVectorManipulator14L : public ISchemaCollectionManipulator {
    int GetCount(void*) override;
    void* GetElement(void*, int) override;
    void Swap(void*, int, int) override;
    void InsertBefore(void*, int, int) override;
    void RemoveMultiple(void*, int, int) override;
    void SetCount(void*, int) override;
    static CSchemaUtlVectorManipulator14L<T> s_Manipulator;
};

// ============================================================================
// 1. server.dll:0x994e50 (724 B) — CAttributeContainer
// ============================================================================
class CAttributeManager {
public:
    typedef CAttributeManager ThisClass;

    virtual void* Schema_DynamicBinding() { return nullptr; }                                                 // slot 0 (+0x00)
    virtual void AttrMgrSlot1() {}                                                                            // slot 1 (+0x08)
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nIdx, ChangeAccessorFieldPathIndex_t path) {} // slot 2 (+0x10)
    virtual void AttrMgrSlot3() {}                                                                            // slot 3 (+0x18)
    virtual void AttrMgrSlot4() {}                                                                            // slot 4 (+0x20)
    virtual ~CAttributeManager() {}                                                                           // slot 5 (+0x28)

    CAttributeManager& operator=(const CAttributeManager& src); // src: server.dll:0x9db050

    CUtlVector<int32_t> m_Providers;                             // +0x08..+0x1f
    CUtlVector<int32_t> m_Receivers;                             // +0x20..+0x37
    CNetworkVar(int32_t, m_iReapplyProvisionParity);             // +0x38
    CHandleInit14L m_hOuter;                                     // +0x3c
    bool m_bPreventLoopback;                                     // +0x40
    CNetworkVar(int32_t, m_ProviderType);                        // +0x44
    CUtlVector<CAttributeManagerCachedFloat14L> m_CachedResults; // +0x48..+0x5f
    int32_t m_iOldReapplyProvisionParity;                        // +0x60

    CAttributeManager()
    {
        m_iReapplyProvisionParity = 0;
        m_bPreventLoopback = false;
        m_ProviderType = 0;
        m_iOldReapplyProvisionParity = 0;
    }
};
static_assert(sizeof(CAttributeManager) == 0x68, "CAttributeManager size");

class CEconItemViewSubAttr {
public:
    void Clear();                                                // src: server.dll:0x999620
    void CopyFrom(const CEconItemViewSubAttr& src, bool bFlag);  // src: server.dll:0x999b60
    uint64_t m_aSubData[5];
};
static_assert(sizeof(CEconItemViewSubAttr) == 0x28, "CEconItemViewSubAttr size");

class CEconItemViewBase {
public:
    CEconItemViewBase(); // src: server.dll:0x9c6920
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CEconItemViewBase() {}
    void CopyBase(const CEconItemViewBase& src); // src: server.dll:0x9c6f90
    uint64_t m_aBaseData[(0xb0 - 8) / 8];
};
static_assert(sizeof(CEconItemViewBase) == 0xb0, "CEconItemViewBase size");

class CEconItemView : public CEconItemViewBase {
public:
    CEconItemViewSubAttr m_SubAttr; // +0xb0..+0xd7

    CEconItemView& operator=(const CEconItemView& src)
    {
        if (&src != this) {
            CopyBase(src);
            m_SubAttr.Clear();
            m_SubAttr.CopyFrom(src.m_SubAttr, false);
        }
        return *this;
    }
};
static_assert(sizeof(CEconItemView) == 0xd8, "CEconItemView size");

class CAttributeContainer : public CAttributeManager {
public:
    class NetworkVar_m_Item : public CEconItemView {
    };
    NetworkVar_m_Item m_Item; // +0x68..+0x13f

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        SchemaClassFieldStorage<CAttributeContainer>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("CEconItemView");
    }
};
static_assert(sizeof(CAttributeContainer) == 0x140, "CAttributeContainer size");

// ============================================================================
// 2. server.dll:0x426e10 (632 B) — CBaseAnimatingOverlayController
// ============================================================================
class CSkeletonAnimationController {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    uint64_t m_pSkeletonInstance;                             // +0x08
};
static_assert(sizeof(CSkeletonAnimationController) == 0x10, "CSkeletonAnimationController size");

class IAnimGraphSequenceFinishedListener {
public:
    virtual void OnAnimGraphSequenceFinished() {}
};

class CBaseAnimatingController
    : public CSkeletonAnimationController
    , public IAnimGraphSequenceFinishedListener
{
public:
    CBaseAnimatingController();                                             // src: server.dll:0x6faac0
    CBaseAnimatingController& operator=(const CBaseAnimatingController& src); // src: server.dll:0x4375b0
    uint64_t m_aControllerData[(0x338 - 0x18) / 8];
};
static_assert(sizeof(CBaseAnimatingController) == 0x338, "CBaseAnimatingController size");

class CBaseAnimatingOverlayController : public CBaseAnimatingController {
public:
    CServerNetworkUtlVector14L<CAnimationLayer14L> m_AnimOverlay; // +0x338..+0x37f
    bool m_bOverlayA;                                             // +0x380
    bool m_bOverlayB;                                             // +0x381

    CBaseAnimatingOverlayController()
        : m_bOverlayA(false)
        , m_bOverlayB(false)
    {}
    ~CBaseAnimatingOverlayController(); // src: server.dll:0x437040

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        CSchemaType* pLayerType = pScope->FindType_DeclaredClass("CAnimationLayer");
        SchemaClassFieldStorage<CBaseAnimatingOverlayController>::s_Fields[0].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", 0x18, 8, 0xb0, pLayerType,
                &CSchemaUtlVectorManipulator14L<CAnimationLayer14L>::s_Manipulator);
    }
};
static_assert(sizeof(CBaseAnimatingOverlayController) == 0x388, "CBaseAnimatingOverlayController size");

template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CAttributeContainer>(int, void*, const void*);
template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CBaseAnimatingOverlayController>(int, void*, const void*);
