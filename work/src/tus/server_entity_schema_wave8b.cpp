// src: server.dll entity SchemaVirtualClassOps Wave 8b (3 canonical 14.29.30148 funcs = 885 B):
//      0x875120 SchemaVirtualClassOps<CLightGlow> (353 B)
//      0x2cb620 SchemaVirtualClassOps<CDAC_NPC_AssassinBase> (302 B)
//      0x828cd0 SchemaVirtualClassOps<CEnvScreenEffect> (230 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

#include "source2/tier0_memalloc.h"
#include "source2/networkvar.h"

template <class T, class Changer>
class CNetworkVarZeroMem {
public:
    CNetworkVarZeroMem() { memset(&m_Value, 0, sizeof(T)); }
    const T& operator=(const T& val)
    {
        if (m_Value != val) {
            Changer::NetworkStateChanged(this);
            m_Value = val;
        }
        return m_Value;
    }
    T m_Value;
};

#define CNetworkVarZero(type, name) \
    class NetworkVarZ_##name { \
    public: \
        static void NetworkStateChanged(void* pVar) { \
            NetworkVarStateChanged<ThisClass>(pVar, static_cast<uint32_t>(offsetof(ThisClass, name)), ChangeAccessorFieldPathIndex_t()); \
        } \
    }; \
    CNetworkVarZeroMem<type, NetworkVarZ_##name> name

template <typename T>
inline void* SchemaClassNewW8b() { return new T; }

template <typename T>
inline void* SchemaClassConstructW8b(void* pDst) { return ::new (pDst) T; }

template <typename T>
void* SchemaVirtualClassOpsW8b(int nOp, void* pDst, const void* pSrc)
{
    (void)pSrc;
    switch (nOp) {
    case 2:
        return SchemaClassNewW8b<T>();
    case 3:
        delete static_cast<T*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstructW8b<T>(pDst);
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<T*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}

// ============================================================================
// 1. server.dll:0x875120 (353 B) — SchemaVirtualClassOps<CLightGlow>
// ============================================================================
class CBaseModelEntity {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0 (+0x00)
    virtual ~CBaseModelEntity() {}                            // slot 1 (+0x08)
    virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
    virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
    virtual void Slot18(); virtual void Slot19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t path); // slot 20 (+0xa0)

    CBaseModelEntity(); // src: server.dll:0x703570

    uint64_t m_aModelEntityFields[(0x638 - 8) / 8];
};
static_assert(sizeof(CBaseModelEntity) == 0x638, "CBaseModelEntity size");

class CLightGlow : public CBaseModelEntity {
public:
    using ThisClass = CLightGlow;

    CNetworkVarZero(uint32_t, m_nHorizontalSize); // +0x638
    CNetworkVarZero(uint32_t, m_nVerticalSize);   // +0x63c
    CNetworkVarZero(uint32_t, m_nMinDist);        // +0x640
    CNetworkVarZero(uint32_t, m_nMaxDist);        // +0x644
    CNetworkVarZero(uint32_t, m_nOuterMaxDist);   // +0x648
    CNetworkVarZero(float, m_flGlowProxySize);    // +0x64c
    CNetworkVarZero(float, m_flHDRColorScale);    // +0x650

    CLightGlow()
    {
        m_nMaxDist = 0u;
        m_flGlowProxySize = 2.0f;
    }
};
static_assert(sizeof(CLightGlow) == 0x658, "CLightGlow size");

// ============================================================================
// 2. server.dll:0x2cb620 (302 B) — SchemaVirtualClassOps<CDAC_NPC_AssassinBase>
// ============================================================================
class CountdownTimer {
public:
    using ThisClass = CountdownTimer;

    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0 (+0x00)
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t path); // slot 1 (+0x08)

    CNetworkVar(float, m_duration);  // +0x08
    CNetworkVar(float, m_timestamp); // +0x0c

    CountdownTimer()
        : m_duration(0.0f)
        , m_timestamp(-1.0f)
    {}
};
static_assert(sizeof(CountdownTimer) == 0x10, "CountdownTimer size");

class CDAC_NPC {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0 (+0x00)
    virtual ~CDAC_NPC() {}                                    // slot 1 (+0x08)

    CDAC_NPC(); // src: server.dll:0x2aee10

    uint64_t m_aNPCFields[(0x8a0 - 8) / 8];
};
static_assert(sizeof(CDAC_NPC) == 0x8a0, "CDAC_NPC size");

class CDAC_NPC_AssassinBase : public CDAC_NPC {
public:
    CountdownTimer m_LeapCooldownTimer; // +0x8a0
};
static_assert(sizeof(CDAC_NPC_AssassinBase) == 0x8b0, "CDAC_NPC_AssassinBase size");

// ============================================================================
// 3. server.dll:0x828cd0 (230 B) — SchemaVirtualClassOps<CEnvScreenEffect>
// ============================================================================
extern int32_t g_nEntityEFlagsGuard; // src: server.dll:0x1298bd0

class CBaseEntityW8 {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0 (+0x00)
    virtual ~CBaseEntityW8() {}                               // slot 1 (+0x08)
    virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
    virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
    virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21();
    virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25();
    virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29();
    virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33();
    virtual void Slot34(); virtual void Slot35(); virtual void Slot36(); virtual void Slot37();
    virtual void Slot38(); virtual void Slot39(); virtual void Slot40(); virtual void Slot41();
    virtual void Slot42(); virtual void Slot43(); virtual void Slot44(); virtual void Slot45();
    virtual void Slot46(); virtual void Slot47(); virtual void Slot48(); virtual void Slot49();
    virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53();
    virtual void Slot54(); virtual void Slot55(); virtual void Slot56(); virtual void Slot57();
    virtual void Slot58(); virtual void Slot59(); virtual void Slot60(); virtual void Slot61();
    virtual void Slot62(); virtual void Slot63(); virtual void Slot64(); virtual void Slot65();
    virtual void Slot66();
    virtual void OnEFlagsChanged(); // slot 67 (+0x218)

    CBaseEntityW8(); // src: server.dll:0x7cfa00

    void AddEFlags(uint32_t nFlags)
    {
        m_iEFlags |= nFlags;
        if (m_pNetworkedEntity && !m_bDormant) {
            ++g_nEntityEFlagsGuard;
            OnEFlagsChanged();
            --g_nEntityEFlagsGuard;
        }
    }

    void* m_pIdentity;           // +0x08
    void* m_pNetworkedEntity;    // +0x10
    uint8_t m_aEntityMid[0x154]; // +0x18..+0x16c
    bool m_bDormant;             // +0x16c
    uint8_t m_aEntityMid2[0x1cf];// +0x16d..+0x33c
    uint32_t m_iEFlags;          // +0x33c
    uint64_t m_aEntityTail[(0x440 - 0x340) / 8];
};
static_assert(offsetof(CBaseEntityW8, m_pNetworkedEntity) == 0x10, "m_pNetworkedEntity");
static_assert(offsetof(CBaseEntityW8, m_bDormant) == 0x16c, "m_bDormant");
static_assert(offsetof(CBaseEntityW8, m_iEFlags) == 0x33c, "m_iEFlags");
static_assert(sizeof(CBaseEntityW8) == 0x440, "CBaseEntityW8 size");

class CEnvScreenEffect : public CBaseEntityW8 {
public:
    float m_flDuration = 0.0f; // +0x440
    int32_t m_nType = 0;       // +0x444

    CEnvScreenEffect()
    {
        AddEFlags(0x80u);
    }
};
static_assert(sizeof(CEnvScreenEffect) == 0x448, "CEnvScreenEffect size");

template void* SchemaVirtualClassOpsW8b<CLightGlow>(int, void*, const void*);
template void* SchemaVirtualClassOpsW8b<CDAC_NPC_AssassinBase>(int, void*, const void*);
template void* SchemaVirtualClassOpsW8b<CEnvScreenEffect>(int, void*, const void*);
