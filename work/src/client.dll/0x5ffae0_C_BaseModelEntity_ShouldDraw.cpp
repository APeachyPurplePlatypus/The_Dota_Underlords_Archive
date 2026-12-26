// src: vtable slot 82 of C_BaseTrigger, C_PostProcessingVolume and the other C_BaseModelEntity classes (RTTI); schema
//      members m_nMinCPULevel..m_nMaxGPULevel, m_nRenderMode; str "cpu_level" (ConVar client.dll:0x116a150)
// C_BaseModelEntity::ShouldDraw (public SDK c_baseentity.cpp C_BaseEntity::ShouldDraw, with the performance level gates).
// Recipe: game area, 14.29 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/entity_class_init.h"
#include "source2/tier1/convar.h"

extern ConVar cpu_level;            // src: client.dll:0x116a150
extern ConVar r_drawdevvisualizers;      // src: client.dll:0x117d0f0
extern int32_t g_nBodyComponentIndex;    // src: client.dll:0x10a9940 guess: name; the class component slot of the body component

static const uint32_t EF_NODRAW = 0x20;  // src: public SDK const.h
static const int kRenderNone = 10;       // src: public SDK const.h
static const int kRenderDevVisualizer = 11; // guess: name, after the ConVar that hides it

static const int kMaxCPULevel = 2;
static const int kGPULevel = 2; // guess: the highest GPU level, fixed in this build

template <class T> inline T clamp(const T& v, const T& a, const T& b) { return v > b ? b : (a > v ? a : v); }
static inline int GetCPULevel() {
    return clamp(cpu_level.GetInt(), 0, kMaxCPULevel);
}

// The schema level members hold level + 1; zero means "no limit".
static inline bool IsLevelInRange(int nLevel, uint8_t nMin, uint8_t nMax) {
    if (nMin && nMin - 1 > nLevel)
        return false;
    if (nMax && nMax <= nLevel)
        return false;
    return true;
}

static inline C_BaseEntity::CBodyComponentPtr* GetBodyComponent(const CEntityIdentity* pIdentity) {
    CBaseEntity* pInstance = pIdentity->m_pInstance;
    if (!pInstance)
        return nullptr;
    uint16_t nOffset = static_cast<CEntityClass*>(pIdentity->m_pClass)->m_ComponentOffsets[g_nBodyComponentIndex].m_nOffset;
    if (nOffset == 0xffff)
        return nullptr;
    return *reinterpret_cast<C_BaseEntity::CBodyComponentPtr**>(reinterpret_cast<uint8_t*>(pInstance) + nOffset);
}

// client.dll:0x5ffae0 (258 B)
bool C_BaseModelEntity::ShouldDraw() {
    if (m_nRenderMode == kRenderNone)
        return false;
    if (m_nRenderMode == kRenderDevVisualizer && !r_drawdevvisualizers.GetInt())
        return false;
    if (!IsLevelInRange(GetCPULevel(), m_nMinCPULevel, m_nMaxCPULevel))
        return false;
    if (!IsLevelInRange(kGPULevel, m_nMinGPULevel, m_nMaxGPULevel[0]))
        return false;
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(GetBodyComponent(m_pEntity)->m_pSceneNode->GetSkeletonForAnim());
    if (!pSkeleton || !pSkeleton->m_modelState.m_hModel)
        return false;
    if (IsEffectActive(EF_NODRAW))
        return false;
    int32_t nEntityIndex;
    QueryEntityIndex(&nEntityIndex);
    if (nEntityIndex == 0)
        return false;
    return true;
}
