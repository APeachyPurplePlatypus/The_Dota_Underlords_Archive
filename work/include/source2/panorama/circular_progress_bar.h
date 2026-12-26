#pragma once
// src: RTTI .?AVCCircularProgressBar@panorama@@ (vtable client.dll:0xcd14e8); str "CircularProgressBar" (type registration 0x6f8e0),
//      "%s_BG", "%s_FG" (factory 0xb65d20), "min", "max", "value" (0xb65aa0)
#include "source2/panorama_panel2d.h"

namespace panorama {

class CCircularProgressBar : public CPanel2D {
public:
    CCircularProgressBar(CPanel2D* pParent, const char* pszID);
    virtual ~CCircularProgressBar() {}
    virtual bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override; // src: client.dll:0xb65aa0

    void SetMin(float flMin) { // guess: names of the three setters, after the properties
        if (flMin != m_flMin) {
            m_flMin = flMin;
            UpdateClip();
        }
    }
    void SetMax(float flMax) {
        if (flMax != m_flMax) {
            m_flMax = flMax;
            UpdateClip();
        }
    }
    void SetValue(float flValue); // src: client.dll:0x12f9b0
    void UpdateClip();            // src: client.dll:0xb65f00; guess: name

    float m_flMin;            // +0x20
    float m_flMax;            // +0x24
    float m_flValue;          // +0x28
    CPanel2D* m_pBackground;  // +0x30 child "%s_BG"
    CPanel2D* m_pForeground;  // +0x38 child "%s_FG"
};
static_assert(sizeof(CCircularProgressBar) == 0x40, "panorama::CCircularProgressBar size");

} // namespace panorama
