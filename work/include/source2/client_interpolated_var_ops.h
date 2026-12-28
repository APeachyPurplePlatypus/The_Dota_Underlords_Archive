#pragma once
// src: RTTI (.?AV?$CInterpolatedVarArrayBase@VVector@@$0A@$0A@V?$CGlobalInterpolationLerpFuncs@VVector@@@@@@,
//            .?AV?$CInterpolatedVarProcedural@M@@,
//            .?AV?$CInterpolatedVarProceduralUsingOwnerLerp@VCIKInterpolationState@@VCSkeletonInstance@@@@,
//            .?AV?$CInterpolatedVarProceduralUsingOwnerLerp@VCClothSnapshotState@@VCModelState@@@@ in client.dll)
//      imp (tier0.dll!g_pMemAlloc, V_snprintf)
//      str ("%8.3f " in client.dll)
//      disasm client.dll:0x309d90, 0x309cf0, 0x721280, 0x77a550, 0x77b690
// Canonical Source 2 CInterpolatedVarArrayBase extended method declarations
// (reads interpolated_var.h, mathlib_types.h, tier1_containers.h 100% read-only; 0 ODR collisions).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/interpolated_var.h"
#include "source2/mathlib_types.h"
#include "source2/mathlib/transform_simd.h"
#include "source2/tier1_containers.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);

inline void* operator new[](size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}
extern void operator delete[](void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

class CSkeletonInstance;
class CModelState;

// Vector bulk copy helper (client.dll:0x30ac30)
extern void CopyInterpolatedVectors(void* pVar, const Vector* pSrc, int32_t nCount); // src: client.dll:0x30ac30

// IK interpolation state (0x58 B; client.dll:0x77a550)
struct CIKInterpolationState {
    CIKInterpolationState();   // src: client.dll:0xc23fa0
    ~CIKInterpolationState();  // src: client.dll:0xc241c0

    float m_vPos[3];           // +0x00
    float m_flWeight;          // +0x0c
    float m_qRot[4];           // +0x10
    float m_flBlendTime;       // +0x20
    uint32_t m_nFlags;         // +0x24
    void* m_pTarget;           // +0x28
    float m_vPole[3];          // +0x30
    float m_flScale;           // +0x3c
    void* m_pChain;            // +0x40
    void* m_pAux;              // +0x48
    uint64_t m_nBoneMask;      // +0x50
};
static_assert(sizeof(CIKInterpolationState) == 0x58, "CIKInterpolationState size");

// Cloth instance debug info accessed by CClothSnapshotState::GetDebugString (client.dll:0x766b00); guess: struct name
struct CClothInstance {
    uint8_t m_Opaque00[0x250];          // +0x000..+0x250 // RULE-EXCEPTION: filler-member, opaque non-schema span
    const char** m_pNodeNames;          // +0x250

    const char* GetNodeName(uint32_t nNode) const {
        return m_pNodeNames ? m_pNodeNames[nNode] : nullptr;
    }
};
static_assert(offsetof(CClothInstance, m_pNodeNames) == 0x250, "CClothInstance::m_pNodeNames offset");

// Cloth snapshot state (0x78 B; client.dll:0x77b690, 0x766b00; m_vecNodes holds VectorAligned)
struct CClothSnapshotState {
    CClothInstance* m_pSnapshot;        // +0x00
    void* m_pOwner;                     // +0x08
    float m_vBoundsMin[3];              // +0x10
    float m_vBoundsMax[3];              // +0x1c
    float m_flTime;                     // +0x28
    uint32_t m_nReserved2C;             // +0x2c
    CUtlVector<VectorAligned> m_vecNodes; // +0x30..+0x48
    CUtlVector<void*> m_vecSim;         // +0x48..+0x60
    CUtlVector<void*> m_vecConstr;      // +0x60..+0x78

    CClothSnapshotState() : m_pSnapshot(nullptr) {}
    ~CClothSnapshotState();             // src: client.dll:0x768330
    CUtlString GetDebugString() const;  // src: client.dll:0x766b00
};
static_assert(sizeof(CClothSnapshotState) == 0x78, "CClothSnapshotState size");

// Extended CInterpolatedVarArrayBase subclass (inherits frozen CInterpolatedVarArrayBase read-only)
template <typename T, bool ALLOW_STATIC, bool PROCEDURAL, typename LERP_FUNCS>
class CInterpolatedVarArrayOps
    : public CInterpolatedVarArrayBase<T, ALLOW_STATIC, PROCEDURAL, LERP_FUNCS> {
public:
    using Base_t = CInterpolatedVarArrayBase<T, ALLOW_STATIC, PROCEDURAL, LERP_FUNCS>;

    void SetupProcedural(T* pUnused, uint8_t nType);          // slot 1  (0x77a550, 0x77b690)
    CUtlString FormatFloatValue();                            // slot 19 (0x721280)
    void GetInterpolatedValue(T* pOut);                       // slot 36 (0x309cf0)
    void SetInterpolatedValue(const T* pSrc);                 // slot 37 (0x309d90)
};
