// src: called by CDACCameraManager::UpdateView (client.dll:0x63bacc, 0x63bc61)
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_dac_camera_manager.h"
#include "source2/mathlib/vector_inlines.h"

// src: public Source SDK mathlib.h
template <class T>
inline T Lerp(float flPercent, T const& A, T const& B) {
    return A + (B - A) * flPercent;
}

// client.dll:0x63e550
void BlendDACCameraParams(const DACCameraParams& from, const DACCameraParams& to, float flFraction, DACCameraParams* pOut) {
    if (flFraction <= 0.0f) {
        *pOut = from;
        return;
    }
    if (flFraction >= 1.0f)
        *pOut = to; // the shipped code goes on and blends as well

    pOut->m_vecOrigin = Lerp(flFraction, from.m_vecOrigin, to.m_vecOrigin);
    pOut->m_vecTarget = Lerp(flFraction, from.m_vecTarget, to.m_vecTarget);
    pOut->m_flFOV = Lerp(flFraction, from.m_flFOV, to.m_flFOV);
    pOut->m_flZNear = Lerp(flFraction, from.m_flZNear, to.m_flZNear);
    pOut->m_flZFar = Lerp(flFraction, from.m_flZFar, to.m_flZFar);
    pOut->m_bUnknown1c = flFraction < 0.5f ? from.m_bUnknown1c : to.m_bUnknown1c;
    pOut->m_flDofNearBlurry = Lerp(flFraction, from.m_flDofNearBlurry, to.m_flDofNearBlurry);
    pOut->m_flDofNearCrisp = Lerp(flFraction, from.m_flDofNearCrisp, to.m_flDofNearCrisp);
    pOut->m_flDofFarCrisp = Lerp(flFraction, from.m_flDofFarCrisp, to.m_flDofFarCrisp);
    pOut->m_flDofFarBlurry = Lerp(flFraction, from.m_flDofFarBlurry, to.m_flDofFarBlurry);
    pOut->m_flDofTiltToGround = Lerp(flFraction, from.m_flDofTiltToGround, to.m_flDofTiltToGround);
    pOut->m_flUnknown3c = Lerp(flFraction, from.m_flUnknown3c, to.m_flUnknown3c);
    pOut->m_flUnknown40 = Lerp(flFraction, from.m_flUnknown40, to.m_flUnknown40);
}
