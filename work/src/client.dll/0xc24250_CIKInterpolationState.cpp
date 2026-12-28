// Reconstructed Source 2 Translation Unit: CIKInterpolationState (CopyFrom, operator==, target vector lifecycle).
// src: client.dll:0xc24030 (CUtlVector<CIKTargetInterpData>::~CUtlVector, 389 B),
//      client.dll:0xc24250 (CIKInterpolationState::CopyFrom, 652 B),
//      client.dll:0xc24540 (CUtlVector<CIKTargetInterpData>::InsertMultipleBefore, 365 B),
//      client.dll:0xc24810 (CIKInterpolationState::operator==, 588 B).
// Canonical recipe: area=tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/client_ik_interp_state.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/tier1/convar.h"

extern ConVar ik_locks_acquire_threshold; // src: client.dll:0x112e040, init at 0x739a0 ("ik_locks_acquire_threshold", "0.9")

// src: client.dll:0x249570 (recorded as AlmostEqualFloat)
bool AlmostEqualFloat(float a, float b, float flEpsilon);

// src: client.dll:0x259880 (out-of-line vector tolerance comparison)
bool VectorsAreEqual(const Vector& a, const Vector& b, float flTolerance);

// guess: name. src: client.dll:0xadfc30 (CTransform position/orientation tolerance comparison)
bool TransformsAreEqual(const CTransform& a, const CTransform& b, float flPosTol, float flRotTol);

// guess: name. src: client.dll:0xc2580e / 0xc25825 callee (CTransform linear/slerp interpolation)
void CTransform_Lerp(const CTransform* pA, const CTransform* pB, float flFrac, CTransform* pOut);

// src: public/mathlib/mathlib.h
template <class T>
inline T Lerp(float flPercent, const T& A, const T& B) {
    return A + (B - A) * flPercent;
}

// src: public/mathlib/vector.h VectorsAreEqual (inlined in client.dll:0xc24810; called out-of-line at 0x259880 in 0xc251b0).
inline bool VectorsAreEqual(const Vector& src1, const Vector& src2, float tolerance) {
    if (fabsf(src1.x - src2.x) > tolerance)
        return false;
    if (fabsf(src1.y - src2.y) > tolerance)
        return false;
    return fabsf(src1.z - src2.z) <= tolerance;
}

void CIKInterpolationState::CopyFrom(const CIKInterpolationState& other) {
    m_flTimestamp = other.m_flTimestamp;
    m_vPosition = other.m_vPosition;
    m_vVelocity = other.m_vVelocity;
    m_vFacing = other.m_vFacing;
    m_vUp = other.m_vUp;
    m_vAngularVelocity = other.m_vAngularVelocity;
    m_bValid = other.m_bValid;
    m_nSequence = other.m_nSequence;
    m_flCycle = other.m_flCycle;
    if (m_pTargets || other.m_pTargets) {
        if (!other.m_pTargets) {
            delete m_pTargets;
            m_pTargets = nullptr;
        } else {
            if (!m_pTargets) {
                m_pTargets = new CUtlVector<CIKTargetInterpData>();
            }
            m_pTargets->SetCountNonDestructively(other.m_pTargets->Count());
            for (int i = 0; i < other.m_pTargets->Count(); ++i) {
                (*m_pTargets)[i].CopyFrom((*other.m_pTargets)[i]);
            }
        }
    }
}

bool CIKInterpolationState::operator==(const CIKInterpolationState& other) const {
    if (this == &other)
        return true;
    const float flTol = 0.001f;
    if (m_nSequence != other.m_nSequence)
        return false;
    if (!AlmostEqualFloat(m_flCycle, other.m_flCycle, flTol))
        return false;
    if (m_bValid != other.m_bValid)
        return false;
    if (!AlmostEqualFloat(m_flTimestamp, other.m_flTimestamp, flTol))
        return false;
    if (!VectorsAreEqual(m_vPosition, other.m_vPosition, flTol))
        return false;
    if (!VectorsAreEqual(m_vVelocity, other.m_vVelocity, flTol))
        return false;
    if (!VectorsAreEqual(m_vFacing, other.m_vFacing, flTol))
        return false;
    if (!VectorsAreEqual(m_vUp, other.m_vUp, flTol))
        return false;
    if (!VectorsAreEqual(m_vAngularVelocity, other.m_vAngularVelocity, flTol))
        return false;
    if (m_pTargets == other.m_pTargets)
        return true;
    if (!m_pTargets || !other.m_pTargets)
        return false;
    if (m_pTargets->Count() != other.m_pTargets->Count())
        return false;
    for (int i = 0; i < other.m_pTargets->Count(); ++i) {
        if (!((*other.m_pTargets)[i] == (*m_pTargets)[i]))
            return false;
    }
    return true;
}
