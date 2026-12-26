// src: RTTI (server.dll:0x707660, CBaseAnimating InputSetPlaybackRate)
#include <stddef.h>
#include <stdint.h>

struct CInputFloatVariant {
    uint8_t m_aPrefix[0x10];
    union {
        float m_flVal;
        double m_dVal;
    };                    // +0x10
    uint16_t m_fieldType; // +0x18

    float Float() const {
        if (m_fieldType == 0x22)
            return static_cast<float>(m_dVal);
        return m_flVal;
    }
};

class CAnimRateController {
public:
    void** m_pVTable;

    void SetPlaybackRate(float flRate) {
        typedef void (*FnVB0)(CAnimRateController*, float);
        reinterpret_cast<FnVB0>(m_pVTable[0xb0 / 8])(this, flRate);
    }

    float GetPlaybackRate() {
        typedef float (*FnVE8)(CAnimRateController*);
        return reinterpret_cast<FnVE8>(m_pVTable[0xe8 / 8])(this);
    }
};

struct CSkeletonInstanceView {
    uint8_t m_aSkelPrefix[0x3c0];
    CAnimRateController* m_pController; // +0x3c0
};

class CSceneNodeView {
public:
    void** m_pVTable;

    CSkeletonInstanceView* GetSkeletonConst() {
        typedef CSkeletonInstanceView* (*FnV40)(CSceneNodeView*);
        return reinterpret_cast<FnV40>(m_pVTable[0x40 / 8])(this);
    }

    CSkeletonInstanceView* GetSkeletonMutable() {
        typedef CSkeletonInstanceView* (*FnV48)(CSceneNodeView*);
        return reinterpret_cast<FnV48>(m_pVTable[0x48 / 8])(this);
    }
};

class CBaseAnimatingRateInput {
public:
    uint8_t m_aPreScene[0x1a0];
    CSceneNodeView* m_pSceneNode; // +0x1a0
    uint8_t m_aMidFields[0x92b];  // +0x1a8..+0xad3
    bool m_bSequenceFinished;     // +0xad3

    void InputSetPlaybackRate(const CInputFloatVariant* pInput);
};
static_assert(offsetof(CBaseAnimatingRateInput, m_pSceneNode) == 0x1a0, "m_pSceneNode");
static_assert(offsetof(CBaseAnimatingRateInput, m_bSequenceFinished) == 0xad3, "m_bSequenceFinished");

void CBaseAnimatingRateInput::InputSetPlaybackRate(const CInputFloatVariant* pInput) {
    CSkeletonInstanceView* pSkelA = m_pSceneNode->GetSkeletonConst();
    CAnimRateController* pCtrlA = pSkelA ? pSkelA->m_pController : nullptr;
    float flOldRate = pCtrlA->GetPlaybackRate();

    float flNewRate = pInput->Float();

    CSkeletonInstanceView* pSkelB = m_pSceneNode->GetSkeletonMutable();
    CAnimRateController* pCtrlB = pSkelB ? pSkelB->m_pController : nullptr;
    pCtrlB->SetPlaybackRate(flNewRate);

    if ((flOldRate < 0.0f && flNewRate >= 0.0f) || (flOldRate > 0.0f && flNewRate <= 0.0f)) {
        m_bSequenceFinished = false;
    }
}
