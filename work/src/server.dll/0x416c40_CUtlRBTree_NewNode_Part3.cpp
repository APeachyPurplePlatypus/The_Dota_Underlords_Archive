// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`,
//            "CUtlRBTree overflow with %u elements!\n", and embedded MSVC __FUNCTION__ signatures);
//      imp:tier0.dll!_V_strncpy;
//      verified against server.dll (0x416c40, 0x963e60, 0xbd5c60) and
//      client.dll (0x2eb910, 0xbf3ca0) on MSVC 14.29.30037 --profile valve (0 extra flags).

#include "../../include/source2/tier1/utlmap.h"
#include "../../include/source2/tier1/utlrbtree.h"
#include "../../include/source2/server_entities.h"
#include <intrin.h>

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);

// 1. server.dll:0x416c40 / client.dll:0x2eb910 — CPhysicsGameSystem::PhysicsSpawnGroups_t (714 B x 2)
struct ResourceBindingBase_t {
    void* m_pData;
    uint64_t m_nNameHash;
    uint64_t m_nFlags;
    long m_nRefCount;
};
static_assert(offsetof(ResourceBindingBase_t, m_nFlags) == 0x10, "ResourceBindingBase_t::m_nFlags offset");
static_assert(offsetof(ResourceBindingBase_t, m_nRefCount) == 0x18, "ResourceBindingBase_t::m_nRefCount offset");

class IResourceHandleUtils {
public:
    virtual void QueryInterface() = 0;
    virtual void Connect() = 0;
    virtual void Disconnect() = 0;
    virtual void OnStrongHandleAssigned(ResourceBindingBase_t* pBinding, int nOp, void* pHandleAddr) = 0;
};
extern IResourceHandleUtils* g_pResourceHandleUtils;

struct StrongHandleRef_t {
    ResourceBindingBase_t* m_pBinding;
    StrongHandleRef_t() : m_pBinding(nullptr) {}
    StrongHandleRef_t(const StrongHandleRef_t& other) {
        ResourceBindingBase_t* p = other.m_pBinding;
        m_pBinding = p;
        if (p) {
            if ((uint8_t)p->m_nFlags & 0x20) {
                g_pResourceHandleUtils->OnStrongHandleAssigned(p, 2, this);
                p = m_pBinding;
            }
            _InterlockedIncrement(&p->m_nRefCount);
        }
    }
};

struct alignas(16) PhysicsTransform_t {
    float m_flPosition[4];
    float m_flQuaternion[4];
};
static_assert(sizeof(PhysicsTransform_t) == 32, "PhysicsTransform_t size");

struct CPhysicsGameSystem {
    struct alignas(16) PhysicsSpawnGroups_t {
        StrongHandleRef_t m_hResource;
        void* m_pWorld;
        bool m_bFlag;
        void* m_pExtra;
        PhysicsTransform_t m_Transform;
        PhysicsSpawnGroups_t() : m_pWorld(nullptr), m_bFlag(false), m_pExtra(nullptr) {}
    };
};
static_assert(sizeof(CPhysicsGameSystem::PhysicsSpawnGroups_t) == 64, "PhysicsSpawnGroups_t size");

// 2. server.dll:0x8693d0 is in 0x8693d0_BasicGameStatsRecord_NewNode.cpp: its node has no copy constructor of its own.

// 3. server.dll:0x963e60 — CSceneEntity::SpeakEventSound_t (613 B)
// Defined canonically in work/include/source2/server_entities.h (0 ODR).

// 4. server.dll:0xbd5c60 / client.dll:0xbf3ca0 — CResponseCriteriaSet::CritEntry_t (713 B x 2)
struct CResponseCriteriaSet {
    struct CritEntry_t {
        uint16_t m_nSymbol;
        char m_szValue[64];
        float m_flWeight;
        CritEntry_t() : m_nSymbol(0xFFFF), m_flWeight(0.0f) {
            m_szValue[0] = '\0';
        }
        CritEntry_t(const CritEntry_t& other) : m_nSymbol(0xFFFF) {
            m_nSymbol = other.m_nSymbol;
            m_szValue[0] = '\0';
            m_flWeight = other.m_flWeight;
            if (other.m_szValue)
                _V_strncpy(m_szValue, other.m_szValue, 64);
        }
    };
};
static_assert(sizeof(CResponseCriteriaSet::CritEntry_t) == 72, "CritEntry_t size");

template unsigned short CUtlMap<unsigned int, CPhysicsGameSystem::PhysicsSpawnGroups_t, unsigned short, bool (*)(unsigned int const&, unsigned int const&)>::CTree::NewNode(const CUtlMap<unsigned int, CPhysicsGameSystem::PhysicsSpawnGroups_t, unsigned short, bool (*)(unsigned int const&, unsigned int const&)>::Node_t*);
template unsigned short CUtlRBTree<CSceneEntity::SpeakEventSound_t, unsigned short, bool (*)(CSceneEntity::SpeakEventSound_t const&, CSceneEntity::SpeakEventSound_t const&)>::NewNode(const CSceneEntity::SpeakEventSound_t*);
template short CUtlRBTree<CResponseCriteriaSet::CritEntry_t, short, bool (*)(CResponseCriteriaSet::CritEntry_t const&, CResponseCriteriaSet::CritEntry_t const&)>::NewNode(const CResponseCriteriaSet::CritEntry_t*);
